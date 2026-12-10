/**
  ******************************************************************************
  * @file    app_x-cube-ai.c
  * @brief   SSD MobileNetV2 FPNLite W8A16 inference application (ST Edge AI C-API)
  ******************************************************************************
  * @attention
  *
  * Ported from LL_ATON low-level API to the ST Edge AI C-API to match the
  * W8A16 (int8 weights / int16 activations) QDQ ONNX model.
  *
  * Key data-path changes vs the old int8 LL_ATON version:
  *   - INPUT  : model input is S16 with scale=1/128, zp=0.  The camera gives
  *              uint8 pixels 0..255, so we convert px -> (int16_t)(px * 128).
  *              (make_float_onnx.py bakes x/127.5-1 into the graph.)
  *   - OUTPUT : out[0]=scores S16(scale 1/32768), out[1]=boxes S16(1/32768),
  *              out[2]=anchors FLOAT.  We dequantize S16->float32 before the
  *              SSD post-process, which requires float32 inputs.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <string.h>

#include "app_x-cube-ai.h"
#include "main.h"

/* USER CODE BEGIN includes */
#include <math.h>
#include "crop_img.h"
#include "network.h"
#include "network_data.h"
#include "cmw_camera.h"
#include "od_pp_output_if.h"
#include "od_ssd_st_pp_if.h"

/* Number of inference iterations before leaving MX_X_CUBE_AI_Process().
 * Set to 0 to loop forever (blocks osKernelStart). */
#define APP_MAX_FRAMES           (1U)

/* Diagnostics */
#define AI_OUTPUT_FILL_PROBE     (0U)   /* disabled: C-API outputs are S16/F32 */

#define AI_MS(cyc, hz)      ((uint32_t)(((uint64_t)(cyc) * 1000ULL) / (uint64_t)(hz)))
#define AI_MS_FRAC(cyc, hz) ((uint32_t)((((uint64_t)(cyc) * 1000000ULL) / (uint64_t)(hz)) % 1000ULL))

/* Model geometry */
#define AI_MODEL_INPUT_W         (256U)
#define AI_MODEL_INPUT_H         (256U)
#define AI_MODEL_INPUT_BPP       (3U)
#define SSD_NB_CLASSES           (81)
#define SSD_NB_DETECTIONS        (6820)
#define SSD_MAX_BOXES            (64)
#define SSD_CONF_THRESHOLD       (0.5f)
#define SSD_IOU_THRESHOLD        (0.45f)

/* W8A16 quantization parameters (from generated network.c INTQ info) */
#define W8A16_INPUT_SCALE        (0.0078125f)      /* 1/128  : uint8 px -> S16 */
#define W8A16_OUTPUT_SCALE       (0.000030517578125f) /* 1/32768 : S16 -> float */

/* SSD post-processing static configuration */
static od_ssd_st_pp_static_param_t ssd_params = {
    .nb_classes       = SSD_NB_CLASSES,
    .nb_detections    = SSD_NB_DETECTIONS,
    .max_boxes_limit  = SSD_MAX_BOXES,
    .conf_threshold   = SSD_CONF_THRESHOLD,
    .iou_threshold    = SSD_IOU_THRESHOLD,
    .nb_detect        = 0,
    .scratchBuffer    = NULL,
    .boxe_scale       = 1.0f,
    .anchor_scale     = 1.0f,
    .score_scale      = 1.0f,
    .boxe_zero_point  = 0,
    .anchor_zero_point = 0,
    .score_zero_point = 0,
};

static od_pp_outBuffer_t detections[SSD_MAX_BOXES];

/* ---- C-API network state -------------------------------------------------- */
static ai_handle network = AI_HANDLE_NULL;
static ai_buffer *ai_input = NULL;
static ai_buffer *ai_output = NULL;

/* Activations buffer: 7.47 MB -> must live in HyperRAM (0x90000000, 64 MB).
 * The linker script maps section .ai_activations to the HYPERRAM region. */
AI_ALIGNED(32)
__attribute__((section(".ai_activations")))
static ai_u8 activations_1[AI_NETWORK_DATA_ACTIVATION_1_SIZE];

/* Scratch uint8 image buffer for img_crop output (256x256x3) before S16 conversion.
 * Large buffers live in HyperRAM via .ai_activations section (mapped to HYPERRAM). */
AI_ALIGNED(32)
__attribute__((section(".ai_activations")))
static uint8_t img_scratch_u8[AI_MODEL_INPUT_W * AI_MODEL_INPUT_H * AI_MODEL_INPUT_BPP];

/* Dequantized output buffers fed to the SSD post-process */
AI_ALIGNED(32)
__attribute__((section(".ai_activations")))
static float32_t scores_f32[SSD_NB_DETECTIONS * SSD_NB_CLASSES];
AI_ALIGNED(32)
__attribute__((section(".ai_activations")))
static float32_t boxes_f32[SSD_NB_DETECTIONS * 4];
AI_ALIGNED(32)
__attribute__((section(".ai_activations")))
static float32_t anchors_f32[SSD_NB_DETECTIONS * 4];

static int acquire_and_process_data(void);
static int run_inference(void);
static int post_process(void);
/* USER CODE END includes */

/* Entry points --------------------------------------------------------------*/
void set_clk_sleep_mode(void)
{
  __HAL_RCC_XSPIPHYCOMP_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM1_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM2_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM3_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM4_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM5_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM6_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_FLEXRAM_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_CACHEAXIRAM_MEM_CLK_SLEEP_ENABLE();
#if defined (CPU_IN_SECURE_STATE)
  __HAL_RCC_RIFSC_CLK_SLEEP_ENABLE();
  __HAL_RCC_RISAF_CLK_SLEEP_ENABLE();
  __HAL_RCC_IAC_CLK_SLEEP_ENABLE();
#endif
  __HAL_RCC_XSPI1_CLK_SLEEP_ENABLE();
  __HAL_RCC_XSPI2_CLK_SLEEP_ENABLE();
  __HAL_RCC_CACHEAXI_CLK_SLEEP_ENABLE();
  __HAL_RCC_NPU_CLK_SLEEP_ENABLE();
  __HAL_RCC_USART1_CLK_SLEEP_ENABLE();
}

void MX_X_CUBE_AI_Init(void)
{
    __HAL_RCC_AXISRAM2_MEM_CLK_ENABLE();
    __HAL_RCC_AXISRAM3_MEM_CLK_ENABLE();
    __HAL_RCC_AXISRAM4_MEM_CLK_ENABLE();
    __HAL_RCC_AXISRAM5_MEM_CLK_ENABLE();
    __HAL_RCC_AXISRAM6_MEM_CLK_ENABLE();
    RAMCFG_SRAM2_AXI->CR &= ~RAMCFG_CR_SRAMSD;
    RAMCFG_SRAM3_AXI->CR &= ~RAMCFG_CR_SRAMSD;
    RAMCFG_SRAM4_AXI->CR &= ~RAMCFG_CR_SRAMSD;
    RAMCFG_SRAM5_AXI->CR &= ~RAMCFG_CR_SRAMSD;
    RAMCFG_SRAM6_AXI->CR &= ~RAMCFG_CR_SRAMSD;
    set_clk_sleep_mode();
    __HAL_RCC_NPU_CLK_ENABLE();
    __HAL_RCC_NPU_FORCE_RESET();
    __HAL_RCC_NPU_RELEASE_RESET();
    npu_cache_init();

    printf("\r\nNPU network initialization (W8A16 / C-API)\r\n");

    const ai_handle acts[] = { activations_1 };
    ai_error err = ai_network_create_and_init(&network, acts, NULL);
    if (network == AI_HANDLE_NULL) {
      printf("AI init FAILED: type=%d code=%d\r\n", (int)err.type, (int)err.code);
      return;
    }
    ai_input  = ai_network_inputs_get(network, NULL);
    ai_output = ai_network_outputs_get(network, NULL);
    printf("AI in[0] @ 0x%08lX (%lu B, fmt=%d)\r\n",
           (unsigned long)ai_input[0].data,
           (unsigned long)ai_input[0].size, (int)ai_input[0].format);
    printf("AI out[0] @ 0x%08lX  out[1] @ 0x%08lX  out[2] @ 0x%08lX\r\n",
           (unsigned long)ai_output[0].data,
           (unsigned long)ai_output[1].data,
           (unsigned long)ai_output[2].data);

    od_ssd_st_pp_reset(&ssd_params);
}

void MX_X_CUBE_AI_Process(void)
{
  uint32_t frame = 0;
  int res = 0;

  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0UL;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  const uint32_t cpu_hz = HAL_RCC_GetHCLKFreq();

  printf("NPU inference loop - %u frame(s) @ HCLK=%lu Hz\r\n",
         (unsigned int)APP_MAX_FRAMES, (unsigned long)cpu_hz);

  uint32_t pre_min = UINT32_MAX, pre_max = 0UL;
  uint32_t inf_min = UINT32_MAX, inf_max = 0UL;
  uint32_t pst_min = UINT32_MAX, pst_max = 0UL;
  uint64_t pre_sum = 0ULL, inf_sum = 0ULL, pst_sum = 0ULL;

  do {
    uint32_t t0, t1, t2, t3;

    t0 = DWT->CYCCNT;
    res = acquire_and_process_data();
    t1 = DWT->CYCCNT;
    if (res != 0) break;

    res = run_inference();
    t2 = DWT->CYCCNT;
    if (res != 0) break;

    res = post_process();
    t3 = DWT->CYCCNT;
    if (res != 0) break;

    const uint32_t pre_cyc = t1 - t0;
    const uint32_t inf_cyc = t2 - t1;
    const uint32_t pst_cyc = t3 - t2;

    if (pre_cyc < pre_min) pre_min = pre_cyc;
    if (pre_cyc > pre_max) pre_max = pre_cyc;
    pre_sum += pre_cyc;
    if (inf_cyc < inf_min) inf_min = inf_cyc;
    if (inf_cyc > inf_max) inf_max = inf_cyc;
    inf_sum += inf_cyc;
    if (pst_cyc < pst_min) pst_min = pst_cyc;
    if (pst_cyc > pst_max) pst_max = pst_cyc;
    pst_sum += pst_cyc;

    printf("[PERF] f=%lu pre=%lu.%03lums infer=%lu.%03lums post=%lu.%03lums total=%lu.%03lums\r\n",
           (unsigned long)(frame + 1U),
           (unsigned long)AI_MS(pre_cyc, cpu_hz), (unsigned long)AI_MS_FRAC(pre_cyc, cpu_hz),
           (unsigned long)AI_MS(inf_cyc, cpu_hz), (unsigned long)AI_MS_FRAC(inf_cyc, cpu_hz),
           (unsigned long)AI_MS(pst_cyc, cpu_hz), (unsigned long)AI_MS_FRAC(pst_cyc, cpu_hz),
           (unsigned long)AI_MS(pre_cyc + inf_cyc + pst_cyc, cpu_hz),
           (unsigned long)AI_MS_FRAC(pre_cyc + inf_cyc + pst_cyc, cpu_hz));

    frame++;
  } while ((res == 0) && ((APP_MAX_FRAMES == 0U) || (frame < APP_MAX_FRAMES)));

  if (frame > 0U)
  {
    const uint32_t n = frame;
    printf("[PERF] === summary over %lu frame(s), HCLK=%lu Hz ===\r\n",
           (unsigned long)frame, (unsigned long)cpu_hz);
    printf("[PERF] pre   min/avg/max = %lu.%03lu / %lu.%03lu / %lu.%03lu ms\r\n",
           (unsigned long)AI_MS(pre_min, cpu_hz),   (unsigned long)AI_MS_FRAC(pre_min, cpu_hz),
           (unsigned long)AI_MS(pre_sum / n, cpu_hz), (unsigned long)AI_MS_FRAC(pre_sum / n, cpu_hz),
           (unsigned long)AI_MS(pre_max, cpu_hz),   (unsigned long)AI_MS_FRAC(pre_max, cpu_hz));
    printf("[PERF] infer min/avg/max = %lu.%03lu / %lu.%03lu / %lu.%03lu ms\r\n",
           (unsigned long)AI_MS(inf_min, cpu_hz),   (unsigned long)AI_MS_FRAC(inf_min, cpu_hz),
           (unsigned long)AI_MS(inf_sum / n, cpu_hz), (unsigned long)AI_MS_FRAC(inf_sum / n, cpu_hz),
           (unsigned long)AI_MS(inf_max, cpu_hz),   (unsigned long)AI_MS_FRAC(inf_max, cpu_hz));
    printf("[PERF] post  min/avg/max = %lu.%03lu / %lu.%03lu / %lu.%03lu ms\r\n",
           (unsigned long)AI_MS(pst_min, cpu_hz),   (unsigned long)AI_MS_FRAC(pst_min, cpu_hz),
           (unsigned long)AI_MS(pst_sum / n, cpu_hz), (unsigned long)AI_MS_FRAC(pst_sum / n, cpu_hz),
           (unsigned long)AI_MS(pst_max, cpu_hz),   (unsigned long)AI_MS_FRAC(pst_max, cpu_hz));
  }

  printf("%lu frame(s) processed\r\n", (unsigned long)frame);
}

/* USER CODE BEGIN 4 */

/**
 * @brief Snapshot camera frame, crop/resample to 256x256x3 uint8, then convert
 *        to the model's S16 input (px * 128, scale=1/128, zp=0).
 */
static int acquire_and_process_data(void)
{
  int16_t *p_in = (int16_t *)ai_input[0].data;
  const uint32_t n = AI_MODEL_INPUT_W * AI_MODEL_INPUT_H * AI_MODEL_INPUT_BPP;

  img_crop(frame_buffer0, img_scratch_u8, FRAME_W, FRAME_H, BYTES_PER_PIXEL,
           AI_MODEL_INPUT_W, AI_MODEL_INPUT_H, AI_MODEL_INPUT_BPP, IMG_SRC_FMT_M8G8);

  for (uint32_t i = 0U; i < n; ++i) {
    p_in[i] = (int16_t)((uint32_t)img_scratch_u8[i] * 128U);
  }

  SCB_CleanDCache_by_Addr((uint32_t *)p_in, AI_NETWORK_IN_1_SIZE_BYTES);
  return 0;
}

static int run_inference(void)
{
  ai_i32 res = ai_network_run(network, &ai_input[0], &ai_output[0]);
  if (res <= 0) {
    printf("AI run FAILED: %ld\r\n", (long)res);
    return -1;
  }
  return 0;
}

/**
 * @brief Dequantize S16 outputs to float32 and run SSD post-processing.
 *        out[0]=scores S16(1/32768), out[1]=boxes S16(1/32768), out[2]=anchors F32.
 */
#define SSD_PRINT_LIMIT        (16)

static int post_process(void)
{
  const int16_t *pScoresQ = (const int16_t *)ai_output[0].data;
  const int16_t *pBoxesQ  = (const int16_t *)ai_output[1].data;
  const float32_t *pAnchors = (const float32_t *)ai_output[2].data;
  const uint32_t nScores = SSD_NB_DETECTIONS * SSD_NB_CLASSES;
  const uint32_t nBoxes  = SSD_NB_DETECTIONS * 4;

  for (uint32_t i = 0U; i < nScores; ++i)
    scores_f32[i] = (float32_t)pScoresQ[i] * W8A16_OUTPUT_SCALE;
  for (uint32_t i = 0U; i < nBoxes; ++i)
    boxes_f32[i] = (float32_t)pBoxesQ[i] * W8A16_OUTPUT_SCALE;
  memcpy(anchors_f32, pAnchors, nBoxes * sizeof(float32_t));

  /* Raw score diagnostics */
  float32_t smin = 1.0f, smax = 0.0f;
  uint32_t above = 0U;
  for (uint32_t i = 0U; i < nScores; ++i) {
    const float32_t v = scores_f32[i];
    if (v < smin) smin = v;
    if (v > smax) smax = v;
    if (v >= SSD_CONF_THRESHOLD) ++above;
  }
  printf("[PP] scores min=%.3f max=%.3f  >=%.2f : %lu/%lu\r\n",
         (double)smin, (double)smax, (double)SSD_CONF_THRESHOLD,
         (unsigned long)above, (unsigned long)nScores);
  printf("[PP] first16 scores:");
  for (uint32_t i = 0U; i < 16U; ++i) printf(" %.3f", (double)scores_f32[i]);
  printf("\r\n[PP] q-scores raw16:");
  for (uint32_t i = 0U; i < 8U; ++i) printf(" %d", (int)pScoresQ[i]);
  printf("\r\n");

  od_ssd_st_pp_in_centroid_t pp_in = {
      .pScores  = scores_f32,
      .pBoxes   = boxes_f32,
      .pAnchors = anchors_f32,
  };
  od_pp_out_t pp_out = { .pOutBuff = NULL, .nb_detect = 0 };

  int32_t err = od_ssd_st_pp_process(&pp_in, &pp_out, &ssd_params);
  if (err != AI_OD_POSTPROCESS_ERROR_NO) {
    printf("SSD post-process error %ld\r\n", (long)err);
    return -1;
  }

  int32_t nb = pp_out.nb_detect;
  if (nb > SSD_MAX_BOXES) nb = SSD_MAX_BOXES;
  for (int32_t i = 0; i < nb; ++i) detections[i] = pp_out.pOutBuff[i];

  printf("%ld detection(s) (raw=%ld, showing %d)\r\n",
         (long)nb, (long)pp_out.nb_detect, (int)(nb < SSD_PRINT_LIMIT ? nb : SSD_PRINT_LIMIT));
  const int32_t nshow = (nb < SSD_PRINT_LIMIT) ? nb : SSD_PRINT_LIMIT;
  for (int32_t i = 0; i < nshow; i++) {
    printf("  [%ld] cls=%ld conf=%.2f x=%.1f y=%.1f w=%.1f h=%.1f\r\n",
           (long)i, (long)detections[i].class_index,
           (double)detections[i].conf,
           (double)detections[i].x_center, (double)detections[i].y_center,
           (double)detections[i].width, (double)detections[i].height);
  }
  return 0;
}

/* USER CODE END 4 */
#ifdef __cplusplus
}
#endif
