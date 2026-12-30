/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : app_freertos.c
  * Description        : FreeRTOS applicative file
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
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_freertos.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "queue.h"
#include "semphr.h"
#include "cmw_camera.h"
#include "dcmipp.h"
#include "main.h"
#include "app_x-cube-ai.h"
#include "network.h"
#include "app_log.h"
#include "app_jpeg.h"
#include "app_ring.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PrivateIncludes */
void ManualDemoTask(void *argument);
/* USER CODE END PrivateIncludes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* 采集帧槽数量：3 个槽占 0x90500000..0x906AD000，把 0x906AD000 起的 1.3 MB
 * HyperRAM 尾部留给环形日志（见 app_ring.h）。 */
#define SLOT_N               3u
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* 队列 item：槽索引 + 全局帧序号 + 采集时间戳 */
typedef struct {
  uint8_t  slot;
  uint32_t seq;
  uint32_t ts_ms;   /* frame boundary timestamp (HAL_GetTick ms) */
} frame_item_t;

/* 槽池：SLOT_N 个连续帧缓冲，落在 HyperRAM non-cacheable 区（frame_buffer0 之后）。
 * FRAME_BYTES = 832*704 = 585728，是 32 字节倍数，连续放满足 DCMIPP 对齐。
 * 环形日志紧跟在槽之后，编译期校验二者不重叠。 */
#if (APP_RING_BASE_ADDR < (0x90500000UL + SLOT_N * FRAME_BYTES))
#error "APP_RING_BASE_ADDR overlaps frame slots; check SLOT_N / app_ring.h"
#endif
static uint8_t *slot_pool[SLOT_N];

static QueueHandle_t freeQueue, readyQueue;

static volatile uint32_t global_seq          = 0u;  /* 当前正在采集帧的全局序号 */

/* 软件换址状态（VSYNC/FRAME 中断更新）：
 *   cur_write_idx : 当前帧（正在被 DMA 写入）的槽
 *   done_slot/done_seq : 刚写完、待入 readyQueue 的帧
 *   done_valid    : 1=done_* 有效（确实有完整新帧），0=无（freeQueue 空，DMA 覆盖同一槽）
 */
static volatile uint8_t  cur_write_idx       = 0u;
static volatile uint8_t  done_slot           = 0u;
static volatile uint32_t done_seq            = 0u;
static volatile uint32_t done_ts             = 0u;
static volatile uint8_t  done_valid          = 0u;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 256 * 4
};

osThreadId_t cameraTaskHandle;
const osThreadAttr_t cameraTask_attributes = {
  .name = "cameraTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 1024 * 4
};

osThreadId_t processTaskHandle;
const osThreadAttr_t processTask_attributes = {
  .name = "processTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 8192 * 4
};

osThreadId_t aiInitTaskHandle;
const osThreadAttr_t aiInitTask_attributes = {
  .name = "aiInitTask",
  .priority = (osPriority_t) osPriorityAboveNormal,   /* 高于 camera/process，确保最先完成 NPU OSAL 初始化 */
  .stack_size = 2048 * 4
};

osThreadId_t manualDemoTaskHandle;
const osThreadAttr_t manualDemoTask_attributes = {
  .name = "manualDemoTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 1024 * 4
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/* USER CODE BEGIN 5 */
void vApplicationMallocFailedHook(void)
{
}
/* USER CODE END 5 */

/* USER CODE BEGIN 4 */
void vApplicationStackOverflowHook(xTaskHandle xTask, char *pcTaskName)
{
  /* 栈溢出：打印任务名并停在此处，便于定位（否则静默卡死） */
  printf("[STACK OVERFLOW] task=%s\r\n", pcTaskName);
  for (;;) {
    __NOP();
  }
}
/* USER CODE END 4 */

/**
  * @brief  帧完成通知（由 HAL_DCMIPP_PIPE_FrameEventCallback 调用，中断上下文）。
  *         只在 done_valid 有效（确实有完整新帧）时入 readyQueue；否则 DMA 在重复
  *         覆盖同一槽（freeQueue 空），无新帧可入队，跳过。满则丢弃，不阻塞。
  */
void NotifyFrameDone(void)
{
  BaseType_t xWoken = pdFALSE;

  /* 防御：DCMIPP 中断在 MX_DCMIPP_Init 已使能，但 readyQueue 在 MX_FREERTOS_Init
   * 才创建。若初始化期间有残留中断，队列仍为 NULL，直接返回避免空指针 HardFault。 */
  if (readyQueue == NULL) {
    return;
  }

  if (done_valid == 0u) {
    /* freeQueue 空导致没有新帧：DMA 覆盖同一槽，跳过入队 */
    return;
  }

  frame_item_t done;
  done.slot  = done_slot;
  done.seq   = done_seq;
  done.ts_ms = done_ts;
  done_valid = 0u;   /* 消费掉该帧，防止重复入队 */

  /* 入 readyQueue 供推理；满则丢弃该帧（推理背压，正常） */
  if (xQueueSendFromISR(readyQueue, &done, &xWoken) != pdTRUE) {
    /* readyQueue 满：丢弃最新帧 */
  }

  portYIELD_FROM_ISR(xWoken);
}

/**
  * @brief  VSYNC 通知（由 HAL_DCMIPP_PIPE_VsyncEventCallback 调用，中断上下文）。
  *         VSYNC = 新一帧开始。此时上一帧（cur_write_idx 指向的槽）已完整写满：
  *           1) 把上一帧冻结到 done_slot/done_seq 并置 done_valid
  *           2) 从 freeQueue 取新槽写 P1PPM0AR1 换址，cur_write_idx 指向新槽
  *         无空闲槽时：不换址、不置 done_valid（DMA 继续覆盖 cur_write_idx，本帧丢弃）。
  */
void NotifyVsync(DCMIPP_HandleTypeDef *hdcmipp)
{
  BaseType_t xWoken = pdFALSE;
  frame_item_t new_it;

  /* 防御：freeQueue 未创建（初始化期间残留中断）时直接返回，避免空指针 HardFault */
  if (freeQueue == NULL) {
    return;
  }

  if (xQueueReceiveFromISR(freeQueue, &new_it, &xWoken) != pdTRUE) {
    /* 无空闲槽：不换址、不冻结（本帧被覆盖丢弃，DMA 继续写 cur_write_idx） */
    done_valid = 0u;
    /* 覆盖统计只打印第一次，避免每帧刷屏 */
//    static uint32_t overrun_logged = 0u;
//    if (overrun_logged == 0u) {
//      overrun_logged = 1u;
//      printf("[CAP] overrun: no free slot, first at seq=%lu (further silent)\r\n",
//             (unsigned long)global_seq);
//    }
//    printf("[CAP] overrun: no free slot, first at seq=%lu (further silent)\r\n",
//           (unsigned long)global_seq);
  } else {
    /* 上一帧已写满，冻结供 FRAME 中断入队；采集时间戳在此刻取（帧边界） */
    done_slot = cur_write_idx;
    done_seq  = global_seq;
    done_ts   = HAL_GetTick();
    done_valid = 1u;

    new_it.seq = ++global_seq;   /* 新帧序号 */

    /* 换址：单 buffer 模式写 P1PPM0AR1，硬件下一帧写入新槽 */
    WRITE_REG(hdcmipp->Instance->P1PPM0AR1, (uint32_t)slot_pool[new_it.slot]);
    cur_write_idx = new_it.slot;
    /* 仅第一次打印换址结果，确认采集链路工作后静默 */
//    static uint32_t capture_logged = 0u;
//    if (capture_logged == 0u) {
//      capture_logged = 1u;
//      printf("[CAP] first frame seq=%lu -> slot=%u @ 0x%08lX\r\n",
//             (unsigned long)new_it.seq, (unsigned)new_it.slot,
//             (unsigned long)(uint32_t)slot_pool[new_it.slot]);
//    }
//    printf("[CAP] first frame seq=%lu -> slot=%u @ 0x%08lX\r\n",
//           (unsigned long)new_it.seq, (unsigned)new_it.slot,
//           (unsigned long)(uint32_t)slot_pool[new_it.slot]);
  }

  portYIELD_FROM_ISR(xWoken);
}

/**
 * @brief  NPU 运行时/OSAL 初始化任务：在调度器启动后、camera/process 任务
 *         运行前，完成 LL_ATON_OSAL_INIT()（创建 FreeRTOS 信号量）与网络
 *         实例初始化。完成后自行删除，只运行一次。
 *
 * 背景：FreeRTOS 版 NPU 库的 OSAL 初始化调用 xSemaphoreCreate*Static 等 API，
 * 若在 main() 裸机阶段（osKernelStart 之前）调用会触发 configASSERT 失败 ->
 * taskDISABLE_INTERRUPTS() 死锁，永久屏蔽 TIM1 中断导致 HAL_Delay 卡死。
 */
void AIInitTask(void *argument)
{
  (void)argument;

  MX_X_CUBE_AI_OSAL_Init();

  /* 初始化完成，删除本任务（osThreadExit 会让调度器回收资源） */
  osThreadExit();
}

/**
 * @brief  采集任务：仅负责启动 DCMIPP 连续模式，之后采集、换址、入队全由
 *         VSYNC/FRAME 中断自主完成，本任务无需参与（保留保活即可）。
 */
void CameraTask(void *argument)
{
  frame_item_t in1;

  /* 首帧先取一个空闲槽启动 */
  if (xQueueReceive(freeQueue, &in1, portMAX_DELAY) != pdTRUE) {
    printf("[Camera] no free slot\r\n");
    for (;;) osDelay(10);
  }
  in1.seq = ++global_seq;
  cur_write_idx = in1.slot;

  if (CMW_CAMERA_Start(DCMIPP_PIPE1, slot_pool[in1.slot], DCMIPP_MODE_CONTINUOUS) != CMW_ERROR_NONE) {
    printf("[Camera] Start failed\r\n");
    osDelay(10);
  }
  printf("[Camera] Started (slot %u @ 0x%08lX)\r\n",
         (unsigned)in1.slot, (unsigned long)(uint32_t)slot_pool[in1.slot]);

  for (;;) {
    osDelay(10);   /* 保活：采集/入队由硬件 + 中断驱动，本任务不参与数据搬运 */
  }
}

/**
 * @brief  推理任务：取 readyQueue 槽 -> crop+推理+后处理，槽归还 freeQueue。
 */
void ProcessTask(void *argument)
{
  frame_item_t it;
  uint32_t frames = 0u;
  bool prev_has = false;

  for (;;) {
    if (xQueueReceive(readyQueue, &it, portMAX_DELAY) != pdTRUE)
      continue;

    uint8_t *src = slot_pool[it.slot];
    uint32_t infer_ms = 0u;

#if APP_JPEG_PROBE_ENABLE
    /* 硬件 JPEG 编码当前帧到内部 SRAM（s_out_buf），成功后再写入环形日志 */
    int jrc = app_jpeg_probe_frame(src, it.seq);
#else
    int jrc = APP_JPEG_ERR_PARAM;
#endif

    /* crop + NPU 推理 + 后处理 */
    int rc = AI_RunInference(src, &infer_ms);
    frames++;

    od_pp_outBuffer_t best;
    uint32_t det_ts = 0u;
    bool has = (rc == 0) && AI_GetBestDetection(&best, &det_ts, 0.5f);
    uint32_t ndet = AI_GetDetectionCount();

    /* 日志节流：前 5 帧 + 每 10 帧 + 检测有无切换时，避免刷屏拖慢帧率 */
    if ((frames <= 5u) || ((frames % 10u) == 0u) || (has != prev_has)) {
      if (has) {
        printf("[INFER] #%lu seq=%lu infer=%lums det=%lu best=cls%ld conf=%d cx=%d w=%d\r\n",
               (unsigned long)frames, (unsigned long)it.seq,
               (unsigned long)infer_ms, (unsigned long)ndet,
               (long)best.class_index, (int)(best.conf * 100.0f),
               (int)(best.x_center * 100.0f), (int)(best.width * 100.0f));
      } else {
        printf("[INFER] #%lu seq=%lu infer=%lums det=%lu\r\n",
               (unsigned long)frames, (unsigned long)it.seq,
               (unsigned long)infer_ms, (unsigned long)ndet);
      }
    }
    prev_has = has;

    /* 帧日志：JPEG 关键帧 + 检测列表 -> HyperRAM 环形缓冲（app_ring，最多 5 框、阈值 0.5） */
    if (jrc == APP_JPEG_OK) {
      od_pp_outBuffer_t det_src[APP_RING_MAX_DET];
      app_ring_det_t    det_pack[APP_RING_MAX_DET];
      uint32_t nd = 0u;

      if (rc == 0) {
        nd = AI_GetDetections(det_src, APP_RING_MAX_DET, 0.5f);
      }
      nd = app_ring_pack_dets(det_src, nd, det_pack, APP_RING_MAX_DET);

      uint32_t prev_evicted = app_ring_ctrl()->total_evicted;
      uint32_t roff = 0u, rlen = 0u;
      int rrc = app_ring_append_jpeg(it.seq, it.ts_ms, det_pack, nd,
                                     app_jpeg_out_buf(), g_jpeg_probe_size,
                                     &roff, &rlen);
      const app_ring_ctrl_t *c = app_ring_ctrl();

      if (rrc == APP_RING_OK) {
        /* 日志节流：前 5 条 + 每 10 条 + 发生覆盖回收时打印 */
        if ((c->total_records <= 5u) || ((c->total_records % 10u) == 0u) ||
            (c->total_evicted != prev_evicted)) {
          printf("[RING] #%lu seq=%lu ts=%lu jpeg=%lu det=%lu off=%lu len=%lu used=%lu/%lu cnt=%lu evict=%lu wrap=%lu\r\n",
                 (unsigned long)c->total_records, (unsigned long)it.seq,
                 (unsigned long)it.ts_ms, (unsigned long)g_jpeg_probe_size,
                 (unsigned long)nd, (unsigned long)roff, (unsigned long)rlen,
                 (unsigned long)c->used, (unsigned long)APP_RING_DATA_SIZE,
                 (unsigned long)c->count, (unsigned long)c->total_evicted,
                 (unsigned long)c->wrapped);
        }
      } else {
        printf("[RING] append FAIL rc=%d seq=%lu jpeg=%lu dropped=%lu\r\n",
               rrc, (unsigned long)it.seq, (unsigned long)g_jpeg_probe_size,
               (unsigned long)c->total_dropped);
      }
    }

    /* 槽归还空闲队列（非阻塞：若满说明 readyQueue 已空、采集未及时取走，直接丢弃防死锁） */
    frame_item_t back = { .slot = it.slot, .seq = it.seq, .ts_ms = it.ts_ms };
    if (xQueueSend(freeQueue, &back, 0) != pdTRUE) {
      printf("[FREE] full, drop slot=%u seq=%lu\r\n",
             (unsigned)it.slot, (unsigned long)it.seq);
      osDelay(10);
    }
  }
}

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  freeQueue   = xQueueCreate(SLOT_N, sizeof(frame_item_t));
  readyQueue  = xQueueCreate(SLOT_N, sizeof(frame_item_t));

  /* 防御：队列创建失败（heap 不足）必须暴露，不能带 NULL 句柄继续运行，
   * 否则后续中断回调 xQueueSendFromISR(NULL) 会 HardFault。
   * 注意：此阶段调度器未启动，不能用 while 重试（xQueueCreate 失败不会自愈），
   * 只能打印错误并停机。 */
  if ((freeQueue == NULL) || (readyQueue == NULL)) {
    printf("[FATAL] queue create failed: free=%p ready=%p\r\n",
           (void *)freeQueue, (void *)readyQueue);
    Error_Handler();
  }

  /* 槽池：frame_buffer0 起的 SLOT_N 个连续帧缓冲 */
  for (uint8_t i = 0; i < SLOT_N; i++) {
    slot_pool[i] = frame_buffer0 + (uint32_t)i * FRAME_BYTES;
    frame_item_t it = { .slot = i, .seq = 0u, .ts_ms = 0u };
    xQueueSend(freeQueue, &it, 0);
  }

  /* HyperRAM 环形日志：紧随帧槽之后的 1.3 MB 区域（见 app_ring.h） */
  if (app_ring_init() != APP_RING_OK) {
    printf("[RING] init failed\r\n");
  }
  /* USER CODE END RTOS_QUEUES */

  /* creation of defaultTask */
  // defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* AIInitTask 优先创建：虽然 osThreadNew 只是注册任务、真正调度在 osKernelStart
   * 之后，但其优先级高于 camera/process，调度器一启动就会最先执行 NPU OSAL 初始化，
   * 确保后续推理任务（ProcessTask -> AI_RunInference）在 OSAL 就绪后才跑。 */
  aiInitTaskHandle  = osThreadNew(AIInitTask,   NULL, &aiInitTask_attributes);
  /* 视觉链路：CameraTask 启动 DCMIPP 采集，ProcessTask 做 SSD 推理 + 后处理
   * （推理结果经 AI_GetBestDetection 供反应式避障规划器读取）。 */
  cameraTaskHandle  = osThreadNew(CameraTask,  NULL, &cameraTask_attributes);
  processTaskHandle = osThreadNew(ProcessTask, NULL, &processTask_attributes);
//  manualDemoTaskHandle = osThreadNew(ManualDemoTask, NULL, &manualDemoTask_attributes);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}
/* USER CODE BEGIN Header_StartDefaultTask */
/**
* @brief Function implementing the defaultTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN defaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END defaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */
