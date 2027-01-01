/**
  ******************************************************************************
  * @file    app_jpeg.h
  * @brief   Hardware JPEG encoder (STM32N6 JPEG IP) helper for grayscale frames.
  *
  * Milestone 1 (probe): compress one captured PIPE1 Y8 frame with the hardware
  * JPEG encoder into an internal SRAM buffer and report the JPEG size, so the
  * replay/record storage budget can be planned from measured numbers.
  *
  * Input  : 8-bit grayscale frame, row stride = pitch (e.g. 804x704 @ 832).
  *          Converted on the fly into 8x8 MCU blocks (JPEG_GRAYSCALE_COLORSPACE)
  *          and streamed to HAL_JPEG_Encode_IT in 8-line strips.
  * Output : baseline grayscale JPEG (SOI..EOI) in caller-supplied buffer.
  *
  * NOTE: JPEG_IRQHandler / HAL_JPEG_MspInit / JPEG HAL callbacks are defined
  *       in app_jpeg.c (single JPEG instance in the system).
  ******************************************************************************
  */
#ifndef APP_JPEG_H
#define APP_JPEG_H

#include <stdint.h>

/* One-shot probe hook in ProcessTask (encode the first captured frame once) */
#ifndef APP_JPEG_PROBE_ENABLE
#define APP_JPEG_PROBE_ENABLE 1
#endif

/* JPEG quality 1..100 used by the probe */
#ifndef APP_JPEG_QUALITY
#define APP_JPEG_QUALITY 75u
#endif

/* Internal SRAM output buffer capacity (must be a multiple of 32 for D-Cache) */
#ifndef APP_JPEG_OUT_CAP
#define APP_JPEG_OUT_CAP (256u * 1024u)
#endif

/* Return codes */
#define APP_JPEG_OK            0
#define APP_JPEG_ERR_PARAM    (-1)
#define APP_JPEG_ERR_INIT     (-2)
#define APP_JPEG_ERR_HW       (-3)
#define APP_JPEG_ERR_TIMEOUT  (-4)
#define APP_JPEG_ERR_OVERFLOW (-5)

int app_jpeg_init(void);

/*
 * Encode one grayscale frame to baseline JPEG (blocking, task context only).
 *   src       : frame pixels (pitch >= width, 8 bpp)
 *   width     : active width in pixels (rounded up to 8 for the encoder;
 *               right-most partial block is padded by replicating the edge pixel)
 *   height    : must be a multiple of 8
 *   quality   : 1..100
 *   out       : destination buffer, 32-byte aligned, capacity out_cap bytes
 *   out_len   : receives JPEG byte count on success
 *   elapsed_ms: optional, receives time spent in HAL ticks
 */
int app_jpeg_encode_gray(const uint8_t *src, uint32_t width, uint32_t height,
                         uint32_t pitch, uint32_t quality,
                         uint8_t *out, uint32_t out_cap,
                         uint32_t *out_len, uint32_t *elapsed_ms);

/* One-shot probe: encode a captured frame into the module's SRAM buffer,
 * log size/time via printf (needs APP_LOG_ENABLE_SWV) and publish results in
 * g_jpeg_probe_*. Returns APP_JPEG_OK on success. */
int app_jpeg_probe_frame(const uint8_t *src, uint32_t seq);

/* Encode one frame into the module's internal SRAM scratch buffer, trim to the
 * true EOI length and copy the JPEG stream into caller's dst (e.g. a HyperRAM
 * log-buffer pool slot).  dst must be 32-byte aligned, dst_cap >= stream size.
 * Blocking, task context only (JPEG hardware is a single instance).
 * Returns APP_JPEG_OK or a negative APP_JPEG_ERR_xxx code. */
int app_jpeg_encode_frame(const uint8_t *src, uint32_t seq,
                          uint8_t *dst, uint32_t dst_cap, uint32_t *out_len);

uint8_t *app_jpeg_out_buf(void);
uint32_t app_jpeg_out_cap(void);

/* Probe results (readable from debugger even when printf is compiled out) */
extern volatile uint32_t g_jpeg_probe_size;  /* true JPEG bytes (trimmed at EOI), 0 = not done / failed */
extern volatile uint32_t g_jpeg_probe_ms;    /* encoding time in ms */
extern volatile uint32_t g_jpeg_probe_seq;   /* frame seq the probe ran on */
extern volatile int32_t  g_jpeg_probe_rc;    /* APP_JPEG_xxx */

#endif /* APP_JPEG_H */
