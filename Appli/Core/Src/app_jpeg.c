/**
  ******************************************************************************
  * @file    app_jpeg.c
  * @brief   Hardware JPEG encoder (STM32N6 JPEG IP) helper for grayscale frames.
  *
  * Data path (milestone 1 probe, no Flash access at all):
  *
  *   slot_pool[slot] (HyperRAM, 804x704 Y8, pitch 832)
  *        |  on-the-fly repack: strip of 8 lines -> 8x8 MCU blocks
  *        v
  *   s_in_buf (internal SRAM, 8 lines = aligned_w*8 bytes)
  *        |  HAL_JPEG_Encode_IT (streaming, pause/resume on input)
  *        v
  *   s_out_buf (internal SRAM, APP_JPEG_OUT_CAP) -> size observed by probe
  *
  * Streaming protocol (mirrors ST's JPEG_EncodingFromOSPI_DMA example):
  *   - GetDataCallback fires when the current input chunk has been consumed:
  *     we mark s_in_empty and pause input. The task context then packs the next
  *     strip, calls HAL_JPEG_ConfigInputBuffer + HAL_JPEG_Resume.
  *   - DataReadyCallback fires on EOC with the remaining tail, or mid-stream
  *     if the output buffer is full (overflow -> abort).
  *   - EncodeCpltCallback fires at EOC after the tail callback.
  *   - Callbacks run in JPEG_IRQHandler (priority 5 >= configMAX_SYSCALL_IRQ):
  *     they only touch volatile flags and give a FreeRTOS binary semaphore.
  *
 * D-Cache notes:
 *   - HAL IT mode transfers data through the CPU (IRQ code reads the input
 *     buffer and stores bytes into s_out_buf), the JPEG IP itself is not a bus
 *     master here. Still, every input chunk is cleaned before use (harmless,
 *     and needed if we later switch to DMA mode), and the output buffer is
 *     clean+invalidated before encode.
 *   - After encode the output has been written BY THE CPU through the cache,
 *     so it MUST be cleaned (write-back), NOT invalidated: invalidating dirty
 *     lines would discard the JPEG stream.  (With HPDMA output it would be
 *     the other way round: invalidate.)
 ******************************************************************************
 */

#include <string.h>
#include "app_jpeg.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "app_log.h"

/* Private defines -----------------------------------------------------------*/
#define JPEG_STRIP_LINES        8u
/* max aligned width supported by the strip buffer (8 lines x 1024 px) */
#define JPEG_CHUNK_MAX          (JPEG_STRIP_LINES * 1024u)
#define JPEG_MIN_OUT_CAP        1024u
#define JPEG_ENCODE_TIMEOUT_MS  3000u

#if ((APP_JPEG_OUT_CAP % 32u) != 0u)
#error "APP_JPEG_OUT_CAP must be a multiple of 32 (D-Cache line)"
#endif

/* Private variables ---------------------------------------------------------*/
static JPEG_HandleTypeDef s_hjpeg;
static SemaphoreHandle_t   s_evt;
static uint8_t             s_ready;

/* streaming input chunk (also used as HAL input buffer) */
static uint8_t s_in_buf[JPEG_CHUNK_MAX] __attribute__((aligned(32)));
/* JPEG output, kept in internal SRAM (A .bss, see linker map check) */
static uint8_t s_out_buf[APP_JPEG_OUT_CAP] __attribute__((aligned(32)));

/* ISR <-> task state */
static volatile uint32_t s_in_cur_len;     /* bytes in current HAL input buffer */
static volatile uint8_t  s_in_empty;       /* 1 = chunk fully consumed, input paused */
static volatile uint8_t  s_done;           /* 1 = EncodeCplt reached */
static volatile uint8_t  s_hw_err;         /* 1 = HAL ErrorCallback hit */
static volatile uint8_t  s_out_overflow;   /* 1 = output buffer filled up */
static volatile uint32_t s_out_len;        /* tail length reported at EOC */
static volatile uint32_t s_out_cap_active; /* output capacity passed for this run */

/* probe results (debugger-visible) */
volatile uint32_t g_jpeg_probe_size;
volatile uint32_t g_jpeg_probe_ms;
volatile uint32_t g_jpeg_probe_seq;
volatile int32_t  g_jpeg_probe_rc;

/* Private functions ---------------------------------------------------------*/
static void jpeg_give_evt(void)
{
  BaseType_t woken = pdFALSE;

  if (s_evt != NULL) {
    (void)xSemaphoreGiveFromISR(s_evt, &woken);
  }
  portYIELD_FROM_ISR(woken);
}

/**
  * @brief  Repack one 8-line strip of the Y8 frame into JPEG MCU order.
  *         MCU = 8x8 block, blocks in row-major order (matches ST jpeg_utils
  *         grayscale convertor / the JPEG IP expectation). Columns past
  *         `width` (up to aligned 8-pixel boundary) replicate the edge pixel.
  */
static void jpeg_pack_strip(const uint8_t *src, uint32_t pitch, uint32_t width,
                            uint32_t blocks, uint32_t strip, uint8_t *dst)
{
  const uint32_t y0 = strip * JPEG_STRIP_LINES;

  for (uint32_t b = 0u; b < blocks; b++) {
    const uint32_t x0 = b << 3;
    uint8_t *d = dst + (b << 6);

    if ((x0 + 8u) <= width) {
      for (uint32_t r = 0u; r < 8u; r++) {
        const uint8_t *row = src + (y0 + r) * pitch + x0;
        uint8_t *o = d + (r << 3);
        for (uint32_t c = 0u; c < 8u; c++) {
          o[c] = row[c];
        }
      }
    } else {
      const uint32_t last = width - 1u;
      for (uint32_t r = 0u; r < 8u; r++) {
        const uint8_t *row = src + (y0 + r) * pitch;
        const uint8_t edge = row[last];
        uint8_t *o = d + (r << 3);
        for (uint32_t c = 0u; c < 8u; c++) {
          const uint32_t x = x0 + c;
          o[c] = (x < width) ? row[x] : edge;
        }
      }
    }
  }
}

/* The JPEG codec writes output in 32-bit words, so HAL's OutDataLength can
 * carry 0..3 zero padding bytes after the real EOI (FF D9). Return the true
 * stream length (index just past the EOI byte) by looking at the last 4 bytes
 * (max padding = 3 bytes to reach a 4-byte boundary). */
static uint32_t jpeg_trim_eoi_len(const uint8_t *buf, uint32_t len)
{
  for (uint32_t i = 0u; (i < 4u) && ((len - i) >= 2u); i++) {
    uint32_t p = len - 1u - i;   /* index of candidate 2nd EOI byte (0xD9) */
    if ((buf[p - 1u] == 0xFFu) && (buf[p] == 0xD9u)) {
      return p + 1u;
    }
  }
  return len;
}

/* Public API ----------------------------------------------------------------*/

uint8_t *app_jpeg_out_buf(void)
{
  return s_out_buf;
}

uint32_t app_jpeg_out_cap(void)
{
  return (uint32_t)sizeof(s_out_buf);
}

int app_jpeg_init(void)
{
  if (s_ready != 0u) {
    return APP_JPEG_OK;
  }

  if (s_evt == NULL) {
    s_evt = xSemaphoreCreateBinary();
    if (s_evt == NULL) {
      return APP_JPEG_ERR_INIT;
    }
  }

  /* JPEG is a RIF-aware peripheral: mark secure+privileged (same as ST example) */
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_JPEG,
                                        RIF_ATTRIBUTE_PRIV | RIF_ATTRIBUTE_SEC);

  s_hjpeg.Instance = JPEG;
  if (HAL_JPEG_Init(&s_hjpeg) != HAL_OK) {
    return APP_JPEG_ERR_INIT;
  }

  s_ready = 1u;
  return APP_JPEG_OK;
}

int app_jpeg_encode_gray(const uint8_t *src, uint32_t width, uint32_t height,
                         uint32_t pitch, uint32_t quality,
                         uint8_t *out, uint32_t out_cap,
                         uint32_t *out_len, uint32_t *elapsed_ms)
{
  int rc = APP_JPEG_OK;
  uint32_t t0;
  uint32_t fed;
  const uint32_t aligned_w = (width + 7u) & ~7u;
  const uint32_t blocks    = aligned_w >> 3;
  const uint32_t chunk_len = aligned_w * JPEG_STRIP_LINES;
  const uint32_t strips    = height / JPEG_STRIP_LINES;
  const uint32_t cap       = out_cap & ~3u;   /* HAL floors to 4-byte multiple */

  if ((src == NULL) || (out == NULL) || (out_len == NULL) ||
      (width == 0u) || (height == 0u) || (pitch < width) ||
      (quality < 1u) || (quality > 100u)) {
    return APP_JPEG_ERR_PARAM;
  }
  if (((height % JPEG_STRIP_LINES) != 0u) || (chunk_len > sizeof(s_in_buf)) ||
      (cap < JPEG_MIN_OUT_CAP) || (((uintptr_t)out & 31u) != 0u)) {
    return APP_JPEG_ERR_PARAM;
  }

  if (s_ready == 0u) {
    rc = app_jpeg_init();
    if (rc != APP_JPEG_OK) {
      return rc;
    }
  }
  /* recover from an earlier Error state (e.g. aborted run) */
  if (HAL_JPEG_GetState(&s_hjpeg) == HAL_JPEG_STATE_ERROR) {
    return APP_JPEG_ERR_HW;
  }

  /* drop any stale semaphore count from the previous run */
  (void)xSemaphoreTake(s_evt, 0);

  s_in_empty       = 0u;
  s_done           = 0u;
  s_hw_err         = 0u;
  s_out_overflow   = 0u;
  s_out_len        = 0u;
  s_out_cap_active = cap;

  JPEG_ConfTypeDef conf;
  /* Header width = real frame width (804), NOT the 8-pixel-aligned feed width:
   * HAL rounds the MCU count up itself (hMCU = ceil(width/8)), it only needs
   * the extra MCU column in the input stream, which jpeg_pack_strip() pads by
   * edge-pixel replication.  Keeping 804 keeps the JPEG SOF dims == frame. */
  conf.ImageWidth        = width;
  conf.ImageHeight       = height;
  conf.ColorSpace        = JPEG_GRAYSCALE_COLORSPACE;
  conf.ChromaSubsampling = JPEG_444_SUBSAMPLING;   /* ignored for grayscale */
  conf.ImageQuality      = quality;
  if (HAL_JPEG_ConfigEncoding(&s_hjpeg, &conf) != HAL_OK) {
    return APP_JPEG_ERR_HW;
  }

  /* The JPEG IP writes the output buffer through the bus: make sure the CPU
   * has no stale/dirty cache lines for it before the IP takes over. */
  SCB_CleanInvalidateDCache_by_Addr((uint32_t *)out, (int32_t)((cap + 31u) & ~31u));

  /* first strip */
  jpeg_pack_strip(src, pitch, width, blocks, 0u, s_in_buf);
  SCB_CleanDCache_by_Addr((uint32_t *)s_in_buf, (int32_t)((chunk_len + 31u) & ~31u));
  s_in_cur_len = chunk_len;
  fed = 1u;

  t0 = HAL_GetTick();
  if (HAL_JPEG_Encode_IT(&s_hjpeg, s_in_buf, chunk_len, out, cap) != HAL_OK) {
    return APP_JPEG_ERR_HW;
  }

  for (;;) {
    if (s_hw_err != 0u) {
      rc = APP_JPEG_ERR_HW;
      break;
    }
    if (s_out_overflow != 0u) {
      rc = APP_JPEG_ERR_OVERFLOW;
      break;
    }
    if (s_done != 0u) {
      break;
    }

    if ((s_in_empty != 0u) && (fed < strips)) {
      /* HAL input is paused, s_in_buf is free to refill with the next strip */
      jpeg_pack_strip(src, pitch, width, blocks, fed, s_in_buf);
      SCB_CleanDCache_by_Addr((uint32_t *)s_in_buf, (int32_t)((chunk_len + 31u) & ~31u));

      taskENTER_CRITICAL();
      s_in_cur_len = chunk_len;
      s_in_empty   = 0u;
      fed++;
      HAL_JPEG_ConfigInputBuffer(&s_hjpeg, s_in_buf, chunk_len);
      (void)HAL_JPEG_Resume(&s_hjpeg, JPEG_PAUSE_RESUME_INPUT);
      taskEXIT_CRITICAL();
      continue;
    }

    if ((HAL_GetTick() - t0) >= JPEG_ENCODE_TIMEOUT_MS) {
      rc = APP_JPEG_ERR_TIMEOUT;
      break;
    }
    (void)xSemaphoreTake(s_evt, pdMS_TO_TICKS(20));
  }

  if (elapsed_ms != NULL) {
    *elapsed_ms = HAL_GetTick() - t0;
  }

  if (rc != APP_JPEG_OK) {
    (void)HAL_JPEG_Abort(&s_hjpeg);
    s_in_empty = 0u;
    s_done = 0u;
    return rc;
  }

  /* CPU (JPEG IRQ handler) wrote the output buffer through the data cache:
   * clean = write back dirty lines to SRAM. Do NOT invalidate here. */
  SCB_CleanDCache_by_Addr((uint32_t *)out, (int32_t)((s_out_len + 31u) & ~31u));
  /* Report the true JPEG stream length: drop the 0..3 word-alignment pad
   * bytes after EOI so record payload_len/CRC and the PC parser see only the
   * complete SOI..EOI stream. */
  *out_len = jpeg_trim_eoi_len(out, s_out_len);
  return APP_JPEG_OK;
}

/* Scan the first bytes of a JPEG stream for SOF0 (FFC0) and extract dims. */
static int jpeg_sof_dims(const uint8_t *buf, uint32_t len, uint32_t *w, uint32_t *h)
{
  uint32_t i;

  for (i = 2u; (i + 9u) < len; i++) {
    if ((buf[i] == 0xFFu) && (buf[i + 1u] == 0xC0u)) {
      *h = ((uint32_t)buf[i + 5u] << 8) | (uint32_t)buf[i + 6u];
      *w = ((uint32_t)buf[i + 7u] << 8) | (uint32_t)buf[i + 8u];
      return 1;
    }
    if ((buf[i] == 0xFFu) && (buf[i + 1u] == 0xDAu)) {
      break;  /* start of scan, no SOF0 before it */
    }
  }
  *w = 0u;
  *h = 0u;
  return 0;
}

int app_jpeg_probe_frame(const uint8_t *src, uint32_t seq)
{
  uint32_t len = 0u;
  uint32_t ms  = 0u;
  int rc = app_jpeg_encode_gray(src, FRAME_W, FRAME_H, FRAME_PITCH, APP_JPEG_QUALITY,
                                s_out_buf, (uint32_t)sizeof(s_out_buf), &len, &ms);

  g_jpeg_probe_seq  = seq;
  g_jpeg_probe_rc   = (int32_t)rc;
  g_jpeg_probe_ms   = ms;

  if (rc == APP_JPEG_OK) {
    const uint32_t kb10 = ((len * 10u) + 512u) / 1024u;
    const unsigned soi0 = (unsigned)s_out_buf[0];
    const unsigned soi1 = (unsigned)s_out_buf[1];
    const unsigned eoi0 = (len >= 2u) ? (unsigned)s_out_buf[len - 2u] : 0u;
    const unsigned eoi1 = (len >= 1u) ? (unsigned)s_out_buf[len - 1u] : 0u;

    uint32_t sof_w = 0u, sof_h = 0u;

    g_jpeg_probe_size = len;
    (void)jpeg_sof_dims(s_out_buf, len, &sof_w, &sof_h);
    printf("[JPEG] seq=%lu OK size=%lu B (%lu.%lu KB) time=%lums q=%u %ux%u SOF=%ux%u SOI=%02X%02X EOI=%02X%02X\r\n",
           (unsigned long)seq, (unsigned long)len,
           (unsigned long)(kb10 / 10u), (unsigned long)(kb10 % 10u),
           (unsigned long)ms, (unsigned)APP_JPEG_QUALITY,
           (unsigned)FRAME_W, (unsigned)FRAME_H,
           (unsigned)sof_w, (unsigned)sof_h,
           soi0, soi1, eoi0, eoi1);
  } else {
    g_jpeg_probe_size = 0u;
    printf("[JPEG] seq=%lu FAIL rc=%d state=%d err=0x%lX time=%lums\r\n",
           (unsigned long)seq, rc,
           (int)HAL_JPEG_GetState(&s_hjpeg),
           (unsigned long)HAL_JPEG_GetError(&s_hjpeg),
           (unsigned long)ms);
  }
  return rc;
}

/* 异步日志链路用：编码到内部 SRAM 的 s_out_buf（JPEG IP 走 CPU/IT 模式，
 * 输出由 CPU 写入，放 SRAM 最快且缓存语义不变），再把 SOI..EOI 裁剪后的
 * 真实字节 memcpy 到调用方的日志缓冲（例如 HyperRAM 缓冲池）。
 * 这样 task2 编码完即可释放 s_out_buf，不需要第二块 256 KB 的内部 SRAM。 */
int app_jpeg_encode_frame(const uint8_t *src, uint32_t seq,
                          uint8_t *dst, uint32_t dst_cap, uint32_t *out_len)
{
  uint32_t len = 0u;
  uint32_t ms  = 0u;
  int rc = app_jpeg_encode_gray(src, FRAME_W, FRAME_H, FRAME_PITCH, APP_JPEG_QUALITY,
                                s_out_buf, (uint32_t)sizeof(s_out_buf), &len, &ms);

  g_jpeg_probe_seq = seq;
  g_jpeg_probe_rc  = (int32_t)rc;
  g_jpeg_probe_ms  = ms;

  if (rc == APP_JPEG_OK) {
    if ((dst == NULL) || (len > dst_cap)) {
      g_jpeg_probe_size = 0u;
      rc = APP_JPEG_ERR_OVERFLOW;
    } else {
      memcpy(dst, s_out_buf, len);
      __DSB();   /* dst 可能位于 HyperRAM(non-cacheable)，保证写入对后续 Flash 读可见 */
      g_jpeg_probe_size = len;
      if (out_len != NULL) {
        *out_len = len;
      }
    }
  } else {
    g_jpeg_probe_size = 0u;
  }

  /* 节流打印：前 5 帧 + 每 20 帧 + 失败必打（printf 慢，不能每帧都打） */
  if ((seq <= 5u) || ((seq % 20u) == 0u) || (rc != APP_JPEG_OK)) {
    const uint32_t kb10 = ((g_jpeg_probe_size * 10u) + 512u) / 1024u;
    printf("[JPEG] seq=%lu %s size=%lu B (%lu.%lu KB) time=%lums\r\n",
           (unsigned long)seq, (rc == APP_JPEG_OK) ? "OK" : "FAIL",
           (unsigned long)g_jpeg_probe_size,
           (unsigned long)(kb10 / 10u), (unsigned long)(kb10 % 10u),
           (unsigned long)ms);
  }
  return rc;
}

/* HAL JPEG MSP / IRQ / callbacks --------------------------------------------*/

void HAL_JPEG_MspInit(JPEG_HandleTypeDef *hjpeg)
{
  if (hjpeg->Instance == JPEG) {
    __HAL_RCC_JPEG_CLK_ENABLE();

    /* IT mode only: no HPDMA channels needed. Priority must be numerically
     * >= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (5) for FromISR APIs. */
    HAL_NVIC_SetPriority(JPEG_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(JPEG_IRQn);
  }
}

void HAL_JPEG_MspDeInit(JPEG_HandleTypeDef *hjpeg)
{
  if (hjpeg->Instance == JPEG) {
    HAL_NVIC_DisableIRQ(JPEG_IRQn);
    __HAL_RCC_JPEG_CLK_DISABLE();
  }
}

/* Vector table entry (startup_stm32n657b0hxq.s) */
void JPEG_IRQHandler(void)
{
  HAL_JPEG_IRQHandler(&s_hjpeg);
}

/**
  * @brief  Input chunk fully consumed: pause input, wake task to refill.
  *         Partial consumption: keep pointing HAL to the remaining bytes.
  */
void HAL_JPEG_GetDataCallback(JPEG_HandleTypeDef *hjpeg, uint32_t NbEncodedData)
{
  if (NbEncodedData >= s_in_cur_len) {
    s_in_empty = 1u;
    (void)HAL_JPEG_Pause(hjpeg, JPEG_PAUSE_RESUME_INPUT);
    jpeg_give_evt();
  } else {
    s_in_cur_len -= NbEncodedData;
    HAL_JPEG_ConfigInputBuffer(hjpeg, s_in_buf + NbEncodedData, s_in_cur_len);
  }
}

/**
  * @brief  Output data ready. With one big output buffer, the only normal hit
  *         is the tail at EOC; a full-buffer hit mid-stream means overflow.
  */
void HAL_JPEG_DataReadyCallback(JPEG_HandleTypeDef *hjpeg, uint8_t *pDataOut, uint32_t OutDataLength)
{
  (void)pDataOut;

  if (OutDataLength >= s_out_cap_active) {
    s_out_overflow = 1u;
    (void)HAL_JPEG_Pause(hjpeg, JPEG_PAUSE_RESUME_OUTPUT);
    jpeg_give_evt();
  } else {
    s_out_len = OutDataLength;
  }
}

void HAL_JPEG_EncodeCpltCallback(JPEG_HandleTypeDef *hjpeg)
{
  (void)hjpeg;
  s_done = 1u;
  jpeg_give_evt();
}

void HAL_JPEG_ErrorCallback(JPEG_HandleTypeDef *hjpeg)
{
  (void)hjpeg;
  s_hw_err = 1u;
  jpeg_give_evt();
}
