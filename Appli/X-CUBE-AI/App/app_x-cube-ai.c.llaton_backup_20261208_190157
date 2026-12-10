
/**
  ******************************************************************************
  * @file    app_x-cube-ai.c
  * @author  X-CUBE-AI C code generator
  * @brief   AI program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

 /*
  * Description
  *   v1.0 - Minimum template to show how to use the Neural ART Embedded Client API
  *          Re-target of the printf function is out-of-scope.
  *
  *   For more information, see the embeded documentation:
  *
  *       [1] %X_CUBE_AI_DIR%/Documentation/index.html
  *
  *   X_CUBE_AI_DIR indicates the location where the X-CUBE-AI pack is installed
  *   typical : C:\Users\[user_name]\STM32Cube\Repository\STMicroelectronics\X-CUBE-AI\7.1.0
  */

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* System headers */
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
#include "cmw_camera.h"
#include "ll_aton.h"
#include "ll_aton_NN_interface.h"
#include "od_pp_output_if.h"
#include "od_ssd_st_pp_if.h"

/* Number of inference iterations before leaving MX_X_CUBE_AI_Process().
 * Set to 0 to loop forever (template behaviour - blocks osKernelStart). */
#define APP_MAX_FRAMES           (1U)

/* --- profiling / tracing switches ---------------------------------------- */
/* EPOCH trace floods the SWV console and distorts timing; off by default.
 * Set to 1 to dump per-epoch buffer addresses again. */
#define AI_EPOCH_TRACE_ENABLE    (1U)
/* Fill the three output regions with a known pattern before the first run and
 * count survivors after. 1 = decisive "did the NPU actually write output?" test. */
#define AI_OUTPUT_FILL_PROBE     (1U)
/* Millisecond + fractional part from DWT cycles (u64 to avoid overflow). */
#define AI_MS(cyc, hz)      ((uint32_t)(((uint64_t)(cyc) * 1000ULL) / (uint64_t)(hz)))
#define AI_MS_FRAC(cyc, hz) ((uint32_t)((((uint64_t)(cyc) * 1000000ULL) / (uint64_t)(hz)) % 1000ULL))

/* Model geometry: ssd_mobilenet_v2_fpnlite_100_256, coco 2017 (80 classes + background) */
#define AI_MODEL_INPUT_W         (256U)
#define AI_MODEL_INPUT_H         (256U)
#define AI_MODEL_INPUT_BPP       (3U)     /* int8 RGB planes */
#define SSD_NB_CLASSES           (81)
#define SSD_NB_DETECTIONS        (6820)   /* anchors produced by the model */
#define SSD_MAX_BOXES            (64)
#define SSD_CONF_THRESHOLD       (0.5f)
#define SSD_IOU_THRESHOLD        (0.45f)

/* SSD post-processing static configuration (od_pp_ssd_st.c) */
static od_ssd_st_pp_static_param_t ssd_params = {
    .nb_classes       = SSD_NB_CLASSES,
    .nb_detections    = SSD_NB_DETECTIONS,
    .max_boxes_limit  = SSD_MAX_BOXES,
    .conf_threshold   = SSD_CONF_THRESHOLD,
    .iou_threshold    = SSD_IOU_THRESHOLD,
    .nb_detect        = 0,
    .scratchBuffer    = NULL,   /* NULL: library reuses the scores buffer as scratch */
    .boxe_scale       = 1.0f,
    .anchor_scale     = 1.0f,
    .score_scale      = 1.0f,
    .boxe_zero_point  = 0,
    .anchor_zero_point = 0,
    .score_zero_point = 0,
};

/* Final detection list (kept outside the model activation buffers) */
static od_pp_outBuffer_t detections[SSD_MAX_BOXES];

static int acquire_and_process_data(void);
static int post_process(void);
#if (AI_EPOCH_TRACE_ENABLE != 0U)
static void AI_EpochTrace(LL_ATON_RT_Callbacktype_t type,
                          const NN_Instance_TypeDef *nn,
                          const EpochBlock_ItemTypeDef *eb);
#endif

/* USER CODE END includes */

/* Entry points --------------------------------------------------------------*/

LL_ATON_DECLARE_NAMED_NN_INSTANCE_AND_INTERFACE(Default)
uint8_t *buffer_in;
uint8_t *buffer_out;

void set_clk_sleep_mode(void)
{
  /* Leave clocks enabled in Low Power modes */
  // Low-power clock enable misc
#if defined (CPU_IN_SECURE_STATE)
  __HAL_RCC_DBG_CLK_SLEEP_ENABLE();
#endif
  __HAL_RCC_XSPIPHYCOMP_CLK_SLEEP_ENABLE();

  // Low-power clock enable for memories
  __HAL_RCC_AXISRAM1_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM2_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM3_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM4_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM5_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_AXISRAM6_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_FLEXRAM_MEM_CLK_SLEEP_ENABLE();
  __HAL_RCC_CACHEAXIRAM_MEM_CLK_SLEEP_ENABLE();
  // LP clock AHB1: None
  // LP clock AHB2: None
  // LP clock AHB3
#if defined (CPU_IN_SECURE_STATE)
  __HAL_RCC_RIFSC_CLK_SLEEP_ENABLE();
  __HAL_RCC_RISAF_CLK_SLEEP_ENABLE();
  __HAL_RCC_IAC_CLK_SLEEP_ENABLE();
#endif
  // LP clock AHB4: None
  // LP clocks AHB5
  __HAL_RCC_XSPI1_CLK_SLEEP_ENABLE();
  __HAL_RCC_XSPI2_CLK_SLEEP_ENABLE();
  __HAL_RCC_CACHEAXI_CLK_SLEEP_ENABLE();
  __HAL_RCC_NPU_CLK_SLEEP_ENABLE();
  // LP clocks APB1: None
  // LP clocks APB2
  __HAL_RCC_USART1_CLK_SLEEP_ENABLE();
  // LP clocks APB4: None
  // LP clocks APB5: None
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
    /* USER CODE BEGIN 5 */
  printf("\r\nNPU network initialization\r\n");

  /* Capture the model input/output buffer addresses (reserved in the
   * activation pools described by the apollo2 memory pool config). */
  const LL_Buffer_InfoTypeDef *ibuffersInfos = LL_ATON_Input_Buffers_Info(&NN_Instance_Default);
  const LL_Buffer_InfoTypeDef *obuffersInfos = LL_ATON_Output_Buffers_Info(&NN_Instance_Default);
  buffer_in  = (uint8_t *)LL_Buffer_addr_start(&ibuffersInfos[0]);
  buffer_out = (uint8_t *)LL_Buffer_addr_start(&obuffersInfos[0]);
  printf("NPU input  buffer @ 0x%08lX (%u B)\r\n", (unsigned long)buffer_in, LL_ATON_DEFAULT_IN_1_SIZE_BYTES);

  LL_ATON_RT_RuntimeInit();
  LL_ATON_RT_Init_Network(&NN_Instance_Default);
  od_ssd_st_pp_reset(&ssd_params);
    /* USER CODE END 5 */
}

void MX_X_CUBE_AI_Process(void)
{
    /* USER CODE BEGIN 6 */
  LL_ATON_RT_RetValues_t ll_aton_rt_ret = LL_ATON_RT_DONE;
  uint32_t frame = 0;
  int res = 0;

  /* DWT cycle counter: TRCENA is already set in main.c, enable CYCCNT here.
   * CYCCNT counts HCLK cycles; WFE only enters Sleep (SLEEPDEEP stays 0), so
   * it keeps counting while the CPU waits for the NPU -> true wall-clock. */
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0UL;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  const uint32_t cpu_hz = HAL_RCC_GetHCLKFreq();

#if (AI_EPOCH_TRACE_ENABLE != 0U)
  LL_ATON_RT_SetNetworkCallback(&NN_Instance_Default, AI_EpochTrace);
#endif

  printf("NPU inference loop - %u frame(s) @ HCLK=%lu Hz\r\n",
         (unsigned int)APP_MAX_FRAMES, (unsigned long)cpu_hz);

  uint32_t pre_min = UINT32_MAX, pre_max = 0UL;
  uint32_t inf_min = UINT32_MAX, inf_max = 0UL;
  uint32_t pst_min = UINT32_MAX, pst_max = 0UL;
  /* 30 frames x ~8 s at 150 MHz overflows a uint32 accumulator, which made
   * the printed "avg" smaller than "min". Keep the sums in 64-bit. */
  uint64_t pre_sum = 0ULL, inf_sum = 0ULL, pst_sum = 0ULL;

  do {
    uint32_t t0, t1, t2, t3;

    /* 1 - acquire + pre-process (DCMIPP snapshot + img_crop from frame buffer) */
    t0 = DWT->CYCCNT;
    res = acquire_and_process_data();
    t1 = DWT->CYCCNT;
    if (res != 0)
      break;

    /* 2 - NPU inference (epoch-block state machine, includes WFE wait time) */
    LL_ATON_RT_Reset_Network(&NN_Instance_Default);
    do {
      ll_aton_rt_ret = LL_ATON_RT_RunEpochBlock(&NN_Instance_Default);
      if (ll_aton_rt_ret == LL_ATON_RT_WFE)
        LL_ATON_OSAL_WFE();
    } while (ll_aton_rt_ret != LL_ATON_RT_DONE);
    t2 = DWT->CYCCNT;

    /* 3 - post-process (scores/boxes/anchors -> detections) */
    if (ll_aton_rt_ret == LL_ATON_RT_DONE)
      res = post_process();
    t3 = DWT->CYCCNT;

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
    /* USER CODE END 6 */
}

/* USER CODE BEGIN 4 */

NN_Instance_TypeDef *AI_GetNetworkInstance(void)
{
    return &NN_Instance_Default;
}

#if (AI_EPOCH_TRACE_ENABLE != 0U)
static void AI_LogEpochBuffers(const LL_Buffer_InfoTypeDef *list,
                               int epoch)
{
    if (list == NULL) return;

    for (const LL_Buffer_InfoTypeDef *b = list;
         b->name != NULL; ++b) {

        if (b->is_param || b->epoch != epoch) continue;

        printf("[EPOCH %d] name=%s addr=%p bytes=%lu " 
               "type=%d bits=%u chpos=%d\r\n",
               epoch,
               b->name,
               (void *)LL_Buffer_addr_start(b),
               (unsigned long)LL_Buffer_len(b),
               (int)b->type,
               (unsigned int)b->nbits,
               (int)b->chpos);

        __NOP(); /* GDB 在这里停下，按刚打印的地址和长度导出 */
    }
}

static void AI_EpochTrace(LL_ATON_RT_Callbacktype_t type,
                          const NN_Instance_TypeDef *nn,
                          const EpochBlock_ItemTypeDef *eb)
{
    if (eb == NULL) return;

    if (type == LL_ATON_RT_Callbacktype_PRE_START) {
      const int epoch = (int)eb->epoch_num;
      printf("[EPOCH %d] START\r\n", epoch);
    }
    else if (type == LL_ATON_RT_Callbacktype_POST_END) {
        const int epoch = (int)eb->epoch_num;
        AI_LogEpochBuffers(LL_ATON_Internal_Buffers_Info(nn), epoch);
        AI_LogEpochBuffers(LL_ATON_Output_Buffers_Info(nn), epoch);
    }
}
#endif /* AI_EPOCH_TRACE_ENABLE */


/**
  * @brief  Snapshot one camera frame and pre-process it into the NPU input buffer.
  * @note   frame_buffer0 (M8G8 / MONO Y8, FRAME_W x FRAME_H, 1 byte/pixel)
  *         is filled by DCMIPP, then cropped/resampled to 256x256x3 and
  *         gray replicated to R/G/B directly into the model input buffer
  *         located in the activation pools.
  * @retval 0 on success, -1 on camera error
  */
static int acquire_and_process_data(void)
{

  /* M8G8 FRAME_W x FRAME_H (1 B/px gray) -> 256x256x3 RGB (gray replicated to
   * R/G/B), straight into the NPU input buffer. Source is frame_buffer1 (the
   * SRAM buffer the DCMIPP DMA actually writes in main.c), NOT frame_buffer0. */
  img_crop(frame_buffer0, buffer_in, FRAME_W, FRAME_H, BYTES_PER_PIXEL,
           AI_MODEL_INPUT_W, AI_MODEL_INPUT_H, AI_MODEL_INPUT_BPP, IMG_SRC_FMT_M8G8);

  /* Make the CPU-written input visible to the NPU (harmless if the region
   * is configured non-cacheable) */
  SCB_CleanDCache_by_Addr((uint32_t *)buffer_in, LL_ATON_DEFAULT_IN_1_SIZE_BYTES);

  return 0;
}

/**
  * @brief  SSD post-processing on the three model outputs.
  *         Output order (see network.h): [0]=scores f32 6820x81,
  *         [1]=boxes f32 6820x4, [2]=anchors f32 6820x4.
  * @retval 0 on success
  */
/* Max number of detections to print. SWV/ITM is slow: printing thousands of
 * lines both floods the console and blocks the inference loop. */
#define SSD_PRINT_LIMIT        (16)

static int post_process(void)
{
  const LL_Buffer_InfoTypeDef *obuffersInfos = LL_ATON_Output_Buffers_Info(&NN_Instance_Default);
  float32_t *pScores  = (float32_t *)LL_Buffer_addr_start(&obuffersInfos[0]);
  float32_t *pBoxes   = (float32_t *)LL_Buffer_addr_start(&obuffersInfos[1]);
  float32_t *pAnchors = (float32_t *)LL_Buffer_addr_start(&obuffersInfos[2]);
  od_ssd_st_pp_in_centroid_t pp_in = {
      .pScores  = pScores,
      .pBoxes   = pBoxes,
      .pAnchors = pAnchors,
  };

  /* Diagnostic: inspect the RAW scores BEFORE post-processing modifies them.
   * scores layout = [nb_detections(6820) x nb_classes(81)] float32.
   * If min/max are garbage or ~all values pass the threshold, the model
   * output / input pipeline is wrong (not the NMS). */
  {
    float32_t smin = 1.0f, smax = 0.0f;
    uint32_t above = 0U;
    const uint32_t n = SSD_NB_DETECTIONS * SSD_NB_CLASSES;
    for (uint32_t i = 0U; i < n; ++i) {
      const float32_t v = pScores[i];
      if (v < smin) smin = v;
      if (v > smax) smax = v;
      if (v >= SSD_CONF_THRESHOLD) ++above;
    }
    printf("[PP] scores min=%.3f max=%.3f  >=%.2f : %lu/%lu\r\n",
           (double)smin, (double)smax, (double)SSD_CONF_THRESHOLD,
           (unsigned long)above, (unsigned long)n);
    printf("[PP] first16 scores:");
    for (uint32_t i = 0U; i < 16U; ++i) printf(" %.3f", (double)pScores[i]);
    printf("\r\n");
    /* Raw bit patterns: healthy probabilities are 0x3F800000 (1.0) down to
     * ~0x3A83126F (1e-3). Values 0x7Fxxxxxx / 0xFFxxxxxx / repeating low
     * bytes mean the output region is unwritten or overwritten. */
    printf("[PP] scores addr=0x%08lX boxes addr=0x%08lX anchors addr=0x%08lX\r\n",
           (unsigned long)pScores, (unsigned long)pBoxes, (unsigned long)pAnchors);
    printf("[PP] raw32 scores:");
    for (uint32_t i = 0U; i < 8U; ++i)
      printf(" %08lX", (unsigned long)(*(uint32_t *)&pScores[i]));
    printf("\r\n[PP] raw32 boxes:");
    for (uint32_t i = 0U; i < 8U; ++i)
      printf(" %08lX", (unsigned long)(*(uint32_t *)&pBoxes[i]));
    printf("\r\n[PP] raw32 anchors:");
    for (uint32_t i = 0U; i < 8U; ++i)
      printf(" %08lX", (unsigned long)(*(uint32_t *)&pAnchors[i]));
    printf("\r\n");
#if (AI_OUTPUT_FILL_PROBE != 0U)
    /* Count how many words still hold the fill pattern. 0 surviving means the
     * NPU overwrote everything; ~5.5M surviving means output epoch never ran
     * or its DMA wrote to a different address. */
    {
      uint32_t sc = 0U, bc = 0U, ac = 0U;
      const uint32_t sn = LL_ATON_DEFAULT_OUT_1_SIZE_BYTES / 4U;
      const uint32_t bn = LL_ATON_DEFAULT_OUT_2_SIZE_BYTES / 4U;
      const uint32_t an = LL_ATON_DEFAULT_OUT_3_SIZE_BYTES / 4U;
      for (uint32_t i = 0U; i < sn; ++i) if (((uint32_t *)pScores)[i]  == 0xA5A5A5A5U) ++sc;
      for (uint32_t i = 0U; i < bn; ++i) if (((uint32_t *)pBoxes)[i]   == 0xB5B5B5B5U) ++bc;
      for (uint32_t i = 0U; i < an; ++i) if (((uint32_t *)pAnchors)[i] == 0xC5C5C5C5U) ++ac;
      printf("[PP] FILL survivors: scores %lu/%lu boxes %lu/%lu anchors %lu/%lu\r\n",
             (unsigned long)sc, (unsigned long)sn,
             (unsigned long)bc, (unsigned long)bn,
             (unsigned long)ac, (unsigned long)an);
    }
#endif
  }

  /* NOTE: ssd_params.max_boxes_limit is applied PER CLASS inside NMS, so the
   * library can legitimately emit up to nb_classes*max_boxes_limit boxes
   * (81*64 = 5184 here). Our detections[] only holds SSD_MAX_BOXES (64).
   * Pass a NULL output buffer so the library reuses the large scores buffer
   * as scratch/output, then clamp to SSD_MAX_BOXES ourselves. */
  od_pp_out_t pp_out = {
      .pOutBuff  = NULL,
      .nb_detect = 0,
  };

  int32_t err = od_ssd_st_pp_process(&pp_in, &pp_out, &ssd_params);
  if (err != AI_OD_POSTPROCESS_ERROR_NO) {
    printf("SSD post-process error %ld\r\n", (long)err);
    return -1;
  }

  int32_t nb = pp_out.nb_detect;
  if (nb > SSD_MAX_BOXES) nb = SSD_MAX_BOXES;   /* guard the local array */

  /* Copy the clamped results into the fixed-size array the caller inspects. */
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
