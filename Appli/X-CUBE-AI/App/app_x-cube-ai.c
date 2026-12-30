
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
#include "app_log.h"

/* Number of inference iterations before leaving MX_X_CUBE_AI_Process().
 * Set to 0 to loop forever (template behaviour - blocks osKernelStart). */
#define APP_MAX_FRAMES           (1U)

/* --- profiling / tracing switches ---------------------------------------- */
/* EPOCH trace floods the SWV console and distorts timing; off by default.
 * Set to 1 to dump per-epoch buffer addresses again. */
#define AI_EPOCH_TRACE_ENABLE    (0U)
/* Fill the three output regions with a known pattern before the first run and
 * count survivors after. 1 = decisive "did the NPU actually write output?" test. */
#define AI_OUTPUT_FILL_PROBE     (1U)
/* Millisecond + fractional part from DWT cycles (u64 to avoid overflow). */
#define AI_MS(cyc, hz)      ((uint32_t)(((uint64_t)(cyc) * 1000ULL) / (uint64_t)(hz)))
#define AI_MS_FRAC(cyc, hz) ((uint32_t)((((uint64_t)(cyc) * 1000000ULL) / (uint64_t)(hz)) % 1000ULL))

/* CPU core clock (CPUCLK = IC1 = PLL1 div1) in Hz. DWT->CYCCNT counts at this
 * rate, so AI_MS() must divide by this value — NOT by SYSCLK/HCLK which are
 * independent (100 MHz / 50 MHz) on STM32N6. Fixed at 600 MHz under 0.81 V
 * (no overdrive). */
#define AI_CPU_CLK_HZ          (600000000U)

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

/* COCO 2017 80 类标签（class_index 为 1~80，索引 0 留空 = background）。
 * 顺序与 coco_2017_80_classes 数据集一致：1=person ... 80=toothbrush。 */
static const char *const coco_labels[SSD_NB_CLASSES] = {
    "background",            /* 0 */
    "person", "bicycle", "car", "motorcycle", "airplane", "bus", "train",
    "truck", "boat", "traffic light", "fire hydrant", "stop sign",
    "parking meter", "bench", "bird", "cat", "dog", "horse", "sheep",
    "cow", "elephant", "bear", "zebra", "giraffe", "backpack", "umbrella",
    "handbag", "tie", "suitcase", "frisbee", "skis", "snowboard",
    "sports ball", "kite", "baseball bat", "baseball glove", "skateboard",
    "surfboard", "tennis racket", "bottle", "wine glass", "cup", "fork",
    "knife", "spoon", "bowl", "banana", "apple", "sandwich", "orange",
    "broccoli", "carrot", "hot dog", "pizza", "donut", "cake", "chair",
    "couch", "potted plant", "bed", "dining table", "toilet", "tv",
    "laptop", "mouse", "remote", "keyboard", "cell phone", "microwave",
    "oven", "toaster", "sink", "refrigerator", "book", "clock", "vase",
    "scissors", "teddy bear", "hair drier", "toothbrush",
};

static int acquire_and_process_data(uint8_t *frame);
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
  printf("\r\nNPU hardware initialization done\r\n");

  /* Capture the model input/output buffer addresses (reserved in the
   * activation pools described by the apollo2 memory pool config).
   * 这些只读缓冲区描述符在硬件初始化后即可安全读取，与 OSAL 无关。 */
  const LL_Buffer_InfoTypeDef *ibuffersInfos = LL_ATON_Input_Buffers_Info(&NN_Instance_Default);
  const LL_Buffer_InfoTypeDef *obuffersInfos = LL_ATON_Output_Buffers_Info(&NN_Instance_Default);
  buffer_in  = (uint8_t *)LL_Buffer_addr_start(&ibuffersInfos[0]);
  buffer_out = (uint8_t *)LL_Buffer_addr_start(&obuffersInfos[0]);
  printf("NPU input  buffer @ 0x%08lX (%u B)\r\n", (unsigned long)buffer_in, LL_ATON_DEFAULT_IN_1_SIZE_BYTES);

  /* NPU 完成中断(NPU0)优先级必须 >= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY(5)，
   * 否则会破坏 FreeRTOS 内核临界区。这里【只设优先级、不使能】——
   * 中断的使能必须延后到推理真正开始(AI_RunInference)时，见下方注释。
   * 若在裸机初始化阶段就 NVIC_EnableIRQ(NPU0_IRQn)，NPU 一旦有完成事件，
   * NPU0_IRQHandler 会在 owner=NULL 时走 IrqErr 分支，把 CPU 拖进异常/卡死，
   * 饿死最低优先级的 TIM1 1ms 时间基准中断 → HAL_Delay 卡死。 */
  NVIC_SetPriority(NPU0_IRQn, 5);

  /* 使能 DWT 周期计数器（供 task 内 AI_RunInference 计时） */
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0UL;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  /* 注意：LL_ATON_RT_RuntimeInit() / LL_ATON_RT_Init_Network() 已从这里移除，
   * 移入 MX_X_CUBE_AI_OSAL_Init()，由 FreeRTOS 调度器启动后的 AIInitTask 调用。
   * 原因：FreeRTOS 版 NPU 库的 LL_ATON_OSAL_INIT() 会调用 xSemaphoreCreate*Static
   * 等 API，这些在调度器启动前调用会导致 configASSERT 失败 ->
   * taskDISABLE_INTERRUPTS() + for(;;) 死锁，永久屏蔽 TIM1 中断，HAL_Delay 卡死。 */
    /* USER CODE END 5 */
}

/* USER CODE BEGIN 6A */
/**
 * @brief  NPU 运行时/OSAL 初始化（必须在 FreeRTOS 调度器启动后调用）。
 *
 * 把原先 MX_X_CUBE_AI_Init() 里依赖 FreeRTOS 的部分拆到这里：
 *   - LL_ATON_RT_RuntimeInit()：内部 LL_ATON_OSAL_INIT() 会创建 FreeRTOS
 *     信号量/互斥量（xSemaphoreCreate*Static），必须在调度器启动后；
 *   - LL_ATON_RT_Init_Network()：模型网络实例初始化。
 *
 * 由 app_freertos.c 的 AIInitTask（高优先级，先于 camera/process 任务）调用，
 * 完成后该任务自行删除。
 */
void MX_X_CUBE_AI_OSAL_Init(void)
{
  LL_ATON_RT_RuntimeInit();
  LL_ATON_RT_Init_Network(&NN_Instance_Default);
  od_ssd_st_pp_reset(&ssd_params);
  printf("NPU OSAL / network runtime initialized\r\n");
}
/* USER CODE END 6A */

void MX_X_CUBE_AI_Process(void)
{
    /* USER CODE BEGIN 6 */
    /* 并行化后不再使用：推理已移入 InferenceTask（见 app_freertos.c 的
     * ProcessTask -> AI_RunInference）。保留此空壳以兼容 CubeMX 生成的调用。 */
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
static int acquire_and_process_data(uint8_t *frame)
{
  /* M8G8 FRAME_W x FRAME_H (1 B/px gray) -> 256x256x3 RGB (gray replicated to
   * R/G/B), straight into the NPU input buffer. */
  img_crop(frame, buffer_in, FRAME_W, FRAME_H, BYTES_PER_PIXEL,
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
/* 每帧检测明细打印开关：默认 0，日志由 ProcessTask 按节流统一打印，
 * 避免在推理热路径里 printf 拖慢帧率。调试检测框时可改为 1。 */
#define AI_VERBOSE_PRINT       (0)

/* 最近一帧推理结果（供避障规划器读取，见 AI_GetBestDetection） */
static volatile uint32_t s_det_count = 0u;
static volatile uint32_t s_det_tick  = 0u;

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

  /* 发布给避障规划器（写完全部行之后再更新计数/时间戳） */
  s_det_count = (uint32_t)nb;
  s_det_tick  = HAL_GetTick();

#if AI_VERBOSE_PRINT
  (void)coco_labels;
  printf("%ld detection(s)\r\n", (long)nb);
  const int32_t nshow = (nb < SSD_PRINT_LIMIT) ? nb : SSD_PRINT_LIMIT;
  for (int32_t i = 0; i < nshow; i++) {
    const int32_t ci = detections[i].class_index;
    const float conf = detections[i].conf;

    /* 野值/无效值过滤：conf 理论上应在 [0,1]。越界（如数据撕裂导致的
     * 天文数字、NaN、负值）一律丢弃，不打印也不参与后续使用。
     * 注意：这只是防御，根因是 img_crop 的 pitch 越界读，需单独修。 */
    if (!(conf >= 0.0f && conf <= 1.0f)) {
      printf("  [%ld] cls=%ld conf=INVALID(%.2f) DROPPED\r\n",
             (long)i, (long)ci, (double)conf);
      continue;
    }

    /* class_index 越界保护（防撕裂读到野值导致数组越界崩溃） */
    const char *label = (ci >= 1 && ci < SSD_NB_CLASSES) ? coco_labels[ci] : "unknown";
    printf("  [%ld] cls=%ld(%s) conf=%.2f x=%.1f y=%.1f w=%.1f h=%.1f\r\n",
           (long)i, (long)ci, label,
           (double)conf,
           (double)detections[i].x_center, (double)detections[i].y_center,
           (double)detections[i].width, (double)detections[i].height);
  }
#else
  (void)coco_labels;
#endif
  return 0;
}

/**
 * @brief  对一帧原始图像做 crop + NPU 推理 + 后处理（供 InferenceTask 调用）。
 * @param  frame     原始帧地址（M8G8, FRAME_W x FRAME_H, 1 B/px）
 * @param  infer_ms  输出 NPU 推理耗时(ms)，传 NULL 不输出
 * @retval 0 成功，负值失败
 */
int AI_RunInference(uint8_t *frame, uint32_t *infer_ms)
{
  LL_ATON_RT_RetValues_t ret;
  uint32_t t0, t1;

  /* 1 - crop 预处理（frame -> buffer_in） */
  if (acquire_and_process_data(frame) != 0)
    return -1;

  /* 2 - NPU 推理（FREERTOS OSAL：LL_ATON_OSAL_WFE() = aton_osal_freertos_wfe()，
   *     阻塞在计数信号量上，让出 CPU 给调度器；NPU 完成中断里 GiveFromISR 唤醒） */
  /* 这里才使能 NPU 完成中断：此时 RTOS OSAL 已初始化(_wfe_sem 信号量就绪)、
   * 且 LL_ATON_OSAL_LOCK_ATON 会建立 owner，NPU0_IRQHandler 才能正确走
   * signal_event 唤醒 WFE，而不是 owner=NULL 的 IrqErr 异常分支。 */
  NVIC_EnableIRQ(NPU0_IRQn);

  t0 = DWT->CYCCNT;
  LL_ATON_RT_Reset_Network(&NN_Instance_Default);
  do {
    ret = LL_ATON_RT_RunEpochBlock(&NN_Instance_Default);
    if (ret == LL_ATON_RT_WFE)
      LL_ATON_OSAL_WFE();
  } while (ret != LL_ATON_RT_DONE);
  t1 = DWT->CYCCNT;

  if (infer_ms != NULL)
    *infer_ms = AI_MS(t1 - t0, AI_CPU_CLK_HZ);

  /* 3 - 后处理 */
  if (ret == LL_ATON_RT_DONE)
    return post_process();

  return -1;
}

uint32_t AI_GetDetectionCount(void)
{
  uint32_t n = s_det_count;
  return (n > SSD_MAX_BOXES) ? SSD_MAX_BOXES : n;
}

uint32_t AI_GetDetections(od_pp_outBuffer_t *out, uint32_t max_out, float conf_threshold)
{
  uint32_t n = s_det_count;
  uint32_t found = 0u;

  if ((out == NULL) || (max_out == 0u)) {
    return 0u;
  }
  if (n > SSD_MAX_BOXES) {
    n = SSD_MAX_BOXES;
  }

  /* Keep the max_out highest-confidence valid detections, sorted descending. */
  for (uint32_t i = 0u; i < n; i++) {
    od_pp_outBuffer_t d = detections[i];
    uint32_t pos;

    if (!(d.conf >= conf_threshold && d.conf <= 1.0f)) {
      continue;
    }
    if (!(d.width > 0.0f) || !(d.height > 0.0f)) {
      continue;
    }
    if (d.class_index < 1 || d.class_index >= SSD_NB_CLASSES) {
      continue;
    }
    if (!isfinite(d.x_center) || !isfinite(d.y_center) ||
        !isfinite(d.width) || !isfinite(d.height)) {
      continue;
    }

    if (found < max_out) {
      pos = found;
      found++;
    } else if (d.conf > out[max_out - 1u].conf) {
      pos = max_out - 1u;
    } else {
      continue;
    }
    while ((pos > 0u) && (d.conf > out[pos - 1u].conf)) {
      out[pos] = out[pos - 1u];
      pos--;
    }
    out[pos] = d;
  }
  return found;
}

uint32_t AI_GetLastFrameTick(void)
{
  /* 最近一帧推理成功（post_process 完成）的时刻；0 = 尚未完成任何一帧 */
  return s_det_tick;
}

bool AI_GetBestDetection(od_pp_outBuffer_t *out, uint32_t *timestamp_ms, float conf_threshold)
{
  uint32_t n = s_det_count;
  if (n > SSD_MAX_BOXES) {
    n = SSD_MAX_BOXES;
  }

  bool found = false;
  od_pp_outBuffer_t best;
  for (uint32_t i = 0u; i < n; i++) {
    od_pp_outBuffer_t d = detections[i];
    /* 与论文 Algorithm 1 一致：置信度须在 [threshold, 1]，写坏的值直接丢弃 */
    if (!(d.conf >= conf_threshold && d.conf <= 1.0f)) {
      continue;
    }
    if (!(d.width > 0.0f) || !(d.height > 0.0f)) {
      continue;
    }
    if (!found || (d.conf > best.conf)) {
      best = d;
      found = true;
    }
  }

  if (found) {
    if (out != NULL) {
      *out = best;
    }
    if (timestamp_ms != NULL) {
      *timestamp_ms = s_det_tick;
    }
  }
  return found;
}

/* USER CODE END 4 */
#ifdef __cplusplus
}
#endif
