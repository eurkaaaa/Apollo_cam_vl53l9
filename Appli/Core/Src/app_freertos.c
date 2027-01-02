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
#include "app_flash.h"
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

/* 帧日志存储后端（编译期二选一，未选中的那一支不参与编译）：
 *   APP_STORAGE_FLASH : NOR Flash 环形日志 app_flash（32 MB @ 0x72000000，掉电保持）
 *   APP_STORAGE_RAM   : HyperRAM 环形缓存 app_ring（1.3 MB @ 0x906AD000，易失）
 * 默认用 Flash；需要回退到 HyperRAM 时只改下面这一行的值即可。 */
#define APP_STORAGE_FLASH    1
#define APP_STORAGE_RAM      0
#ifndef APP_STORAGE_BACKEND
#define APP_STORAGE_BACKEND  APP_STORAGE_FLASH
#endif
#if (APP_STORAGE_BACKEND != APP_STORAGE_FLASH) && (APP_STORAGE_BACKEND != APP_STORAGE_RAM)
#error "APP_STORAGE_BACKEND must be APP_STORAGE_FLASH or APP_STORAGE_RAM"
#endif

/* Flash 日志抽帧：每 N 帧只写 1 帧（1 = 每帧都写）。
 * 四任务异步化后，写盘在低优先级 task4 里，不再阻塞采集/压缩/推理；
 * N 仅用于降低日志密度（跳过的帧 task2 连 JPEG 都不编码），建议保持 1~3。 */
#ifndef APP_FLASH_LOG_EVERY_N
#define APP_FLASH_LOG_EVERY_N  1U
#endif
#if (APP_FLASH_LOG_EVERY_N < 1U) || (APP_FLASH_LOG_EVERY_N > 10U)
#error "APP_FLASH_LOG_EVERY_N must be 1..10 (keep small for real-time)"
#endif

/* ---- 推理开关：采集-only 模式 -----------------------------------------------
 *   1 = 正常四任务链路（采集 + JPEG + NPU 推理 + 日志），飞行/避障用
 *   0 = 只采集 + JPEG + 日志：不建 InferTask，不向 inferQueue 投递，job 只等
 *       task2 一个完成者。日志记录 det_count = 0，payload 只有 JPEG——
 *       PC 侧 replay_flash.py 对 det_count = 0 已兼容（det_bytes = 0 时从
 *       offset 0 直接读 JPEG）。
 *   除了省 CPU/SRAM，真正的红利是 XSPI2：InferTask 不再持 s_xspi2_mutex 让
 *   NPU 从 0x71000000 XIP 读权重，XSPI2 全带宽归 LogTask 擦写。
 *   恢复飞行任务时把这里改回 1 即可。 */
#ifndef APP_INFER_ENABLE
#define APP_INFER_ENABLE       0
#endif

/* job 汇合判据里的推理条件：采集-only 时直接当作通过 */
#if APP_INFER_ENABLE
#define JOB_INFER_OK(job)      ((job)->infer_rc == 0)
#else
#define JOB_INFER_OK(job)      (1)
#endif

/* ---- 飞行控制开关：采集阶段关闭 ---------------------------------------------
 *   1 = 创建 ManualDemoTask（crazyflie_link_init + 避障闭环 + 航点规划）
 *   0 = 不创建：UART7 的 CPX 链路不初始化、不启动 CpxTxTask、不发任何 setpoint，
 *       N6 退化为「相机 + 日志记录仪」，无人机由 cfclient 经 CF 自身无线电手动飞。
 *       与 APP_INFER_ENABLE 正交（可只采集推理、不飞；也可恢复飞行但先不推理）。 */
#ifndef APP_FLIGHT_ENABLE
#define APP_FLIGHT_ENABLE      0
#endif

/* ---- 四任务异步日志链路 ----------------------------------------------------
 *   task1 CameraTask    : 采集(中断 DMA 入 readyQueue) -> 初始化 job，分发给 task2/3
 *   task2 CompressTask  : JPEG 编码 -> 写入 HyperRAM JPEG 日志缓冲池
 *   task3 InferTask     : crop + NPU 推理 + 后处理（权重 XIP 需 XSPI2 memory-mapped）
 *   task4 LogTask       : 等 task2/3 都完成后把 (JPEG + 检测框) 写 Flash（最低优先级）
 *
 * slot 生命周期：task2、task3 都读完原始帧即归还 freeQueue，不等 task4 的
 * ~200ms 擦写；task4 只消费已脱离 slot 的 JPEG 缓冲（池）与拷贝出的检测框。
 *
 * JPEG 日志缓冲池位置（HyperRAM 8 MB @0x90000000..0x90800000，non-cacheable）：
 *   注意 app_ring 恰好结束在 0x90800000（HyperRAM 末尾），它"后面"已没有空间。
 *   - Flash 后端：app_ring 整块 1.38 MB 未使用，直接复用该区域放 3×256 KB；
 *   - RAM 后端  ：app_ring 占用，则改用 NPU pool1 末尾(0x90436F20) 与帧槽
 *                 起始(0x90500000) 之间的 804 KB 空洞（3×256 KB = 768 KB 可放下）。
 */
#define JPEG_LOG_BUFS   3u
#if (APP_STORAGE_BACKEND == APP_STORAGE_FLASH)
#define JPEG_POOL_BASE  APP_RING_BASE_ADDR
#define JPEG_POOL_LIMIT (APP_RING_BASE_ADDR + APP_RING_TOTAL_SIZE)
#else
#define JPEG_POOL_BASE  0x90437000UL
#define JPEG_POOL_LIMIT 0x90500000UL
#endif
#if ((JPEG_POOL_BASE & 31UL) != 0UL)
#error "JPEG pool base must be 32-byte aligned"
#endif
#if ((JPEG_POOL_BASE + (JPEG_LOG_BUFS * APP_JPEG_OUT_CAP)) > JPEG_POOL_LIMIT)
#error "JPEG log buffer pool does not fit in HyperRAM free area"
#endif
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

/* 每槽一份的单帧任务块（slot 归还前同一槽最多一帧在途，见 job_finish） */
typedef struct {
  uint32_t seq;
  uint32_t ts_ms;
  volatile uint8_t pending;   /* 2 = 等 task2 + task3 都完成 */
  int      jpeg_rc;
  int      infer_rc;
  uint8_t *jpeg;              /* 指向 JPEG 日志缓冲池中的一块 */
  uint32_t jpeg_len;
  uint8_t  jpeg_idx;
  uint32_t infer_ms;
  uint32_t ndet;
  app_ring_det_t det[APP_RING_MAX_DET];
} frame_job_t;

/* 交给 task4 的自包含日志项（slot 已/可归还相机，task4 只碰这块拷贝与池缓冲） */
typedef struct {
  uint32_t seq;
  uint32_t ts_ms;
  uint32_t ndet;
  app_ring_det_t det[APP_RING_MAX_DET];
  uint8_t *jpeg;
  uint32_t jpeg_len;
  uint8_t  jpeg_idx;
} log_item_t;

static frame_job_t s_jobs[SLOT_N];

static QueueHandle_t freeQueue, readyQueue;      /* 相机槽：ISR <-> task1 */
static QueueHandle_t compressQueue, inferQueue;  /* task1 -> task2 / task3（uint8_t slot） */
static QueueHandle_t logQueue;                   /* 汇合 -> task4（log_item_t） */
static QueueHandle_t jpegFreeQueue;              /* JPEG 缓冲池空闲索引（uint8_t idx） */
static SemaphoreHandle_t s_xspi2_mutex;          /* task3 推理(权重XIP) <-> task4 Flash 擦写 */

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

osThreadId_t compressTaskHandle;
const osThreadAttr_t compressTask_attributes = {
  .name = "compressTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 2048 * 4
};

osThreadId_t inferTaskHandle;
const osThreadAttr_t inferTask_attributes = {
  .name = "inferTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 8192 * 4
};

osThreadId_t logTaskHandle;
const osThreadAttr_t logTask_attributes = {
  .name = "logTask",
  /* 与 compress/infer 同为 Normal：task2/task3 持续有积压时，低于 Normal 的
   * 任务永远得不到调度（实测 logTask=BelowNormal 被饿死，Flash 日志停写），
   * 且写 Flash 的忙等可被同优先级的压缩任务按时间片轮转共享 CPU。 */
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 2048 * 4
};

osThreadId_t aiInitTaskHandle;
const osThreadAttr_t aiInitTask_attributes = {
  .name = "aiInitTask",
  .priority = (osPriority_t) osPriorityAboveNormal,   /* 高于 camera/process，确保最先完成 NPU OSAL 初始化 */
  .stack_size = 2048 * 4
};

#if APP_FLIGHT_ENABLE
osThreadId_t manualDemoTaskHandle;
const osThreadAttr_t manualDemoTask_attributes = {
  .name = "manualDemoTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 1024 * 4
};
#endif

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

  /* 分发循环：每帧从 readyQueue 取槽，初始化 job 后并行投给 task2 / task3 */
  for (;;) {
    frame_item_t it;
    if (xQueueReceive(readyQueue, &it, portMAX_DELAY) != pdTRUE) {
      continue;
    }

    frame_job_t *job = &s_jobs[it.slot];
    job->seq      = it.seq;
    job->ts_ms    = it.ts_ms;
    job->pending  = (APP_INFER_ENABLE != 0) ? 2u : 1u;   /* 采集-only 时只等 task2 */
    job->jpeg_rc  = -1;
    job->infer_rc = -1;
    job->jpeg     = NULL;
    job->jpeg_len = 0u;
    job->jpeg_idx = 0xFFu;
    job->infer_ms = 0u;
    job->ndet     = 0u;

    uint8_t slot = it.slot;
    /* 队列深度=SLOT_N 且每槽最多一帧在途，发送必有空间；portMAX_DELAY 仅作兜底 */
    (void)xQueueSend(compressQueue, &slot, portMAX_DELAY);
#if APP_INFER_ENABLE
    (void)xQueueSend(inferQueue, &slot, portMAX_DELAY);
#endif
  }
}

/**
 * @brief  汇合点：task2/task3 各自完成后调用。最后一个完成者负责：
 *         1) 条件满足(压缩 OK 且推理 OK)则把自包含日志项投给 task4；
 *         2) 立即把 slot 归还 freeQueue（不等 task4 的 ~200ms Flash 擦写）；
 *         3) 不满足条件时把 JPEG 缓冲归还缓冲池。
 */
static void job_finish(uint8_t slot)
{
  frame_job_t *job = &s_jobs[slot];
  BaseType_t last = pdFALSE;

  taskENTER_CRITICAL();
  if (job->pending > 0u) {
    job->pending--;
    if (job->pending == 0u) {
      last = pdTRUE;
    }
  }
  taskEXIT_CRITICAL();

  if (last == pdFALSE) {
    return;
  }

  const uint32_t seq = job->seq;
  const uint32_t ts  = job->ts_ms;

  if ((job->jpeg_rc == APP_JPEG_OK) && (job->jpeg != NULL) && JOB_INFER_OK(job)) {
    log_item_t item;
    item.seq      = seq;
    item.ts_ms    = ts;
    item.ndet     = job->ndet;
    for (uint32_t i = 0u; i < APP_RING_MAX_DET; i++) {
      item.det[i] = job->det[i];
    }
    item.jpeg     = job->jpeg;
    item.jpeg_len = job->jpeg_len;
    item.jpeg_idx = job->jpeg_idx;

    if (xQueueSend(logQueue, &item, 0) != pdTRUE) {
      /* task4 队列满：丢弃本帧日志，立刻归还 JPEG 缓冲，绝不反压视觉链路 */
      uint8_t idx = item.jpeg_idx;
      (void)xQueueSend(jpegFreeQueue, &idx, 0);
    }
  } else if (job->jpeg != NULL) {
    uint8_t idx = job->jpeg_idx;
    (void)xQueueSend(jpegFreeQueue, &idx, 0);
  }

  frame_item_t back = { .slot = slot, .seq = seq, .ts_ms = ts };
  if (xQueueSend(freeQueue, &back, 0) != pdTRUE) {
    printf("[FREE] full, drop slot=%u seq=%lu\r\n", (unsigned)slot, (unsigned long)seq);
  }
}

/**
 * @brief  task2 压缩任务：JPEG 编码原始帧 -> 拷贝到 HyperRAM JPEG 缓冲池。
 *         缓冲池全忙或编码失败时仅放弃本帧日志，不阻塞。
 */
void CompressTask(void *argument)
{
  (void)argument;

  for (;;) {
    uint8_t slot;
    if (xQueueReceive(compressQueue, &slot, portMAX_DELAY) != pdTRUE) {
      continue;
    }
    frame_job_t *job = &s_jobs[slot];
    job->jpeg_rc  = -1;
    job->jpeg     = NULL;
    job->jpeg_len = 0u;

    if ((job->seq % APP_FLASH_LOG_EVERY_N) == 0u) {
#if APP_JPEG_PROBE_ENABLE
      uint8_t idx;
      if (xQueueReceive(jpegFreeQueue, &idx, 0) == pdTRUE) {
        uint8_t *buf = (uint8_t *)(uintptr_t)(JPEG_POOL_BASE +
                                              (uint32_t)idx * APP_JPEG_OUT_CAP);
        uint32_t len = 0u;
        int rc = app_jpeg_encode_frame(slot_pool[slot], job->seq, buf,
                                       APP_JPEG_OUT_CAP, &len);
        if (rc == APP_JPEG_OK) {
          job->jpeg     = buf;
          job->jpeg_len = len;
          job->jpeg_idx = idx;
          job->jpeg_rc  = APP_JPEG_OK;
        } else {
          (void)xQueueSend(jpegFreeQueue, &idx, 0);
          job->jpeg_rc = rc;
        }
      } else {
        /* 3 块缓冲都被 task4 占着：本帧日志丢弃（task4 忙不过来） */
        job->jpeg_rc = -100;
      }
#endif
    }
    job_finish(slot);
  }
}

/**
 * @brief  task3 推理任务：crop + NPU 推理 + 后处理。
 *         推理期间 NPU 从 0x71000000 XIP 读权重，需要 XSPI2 处于
 *         memory-mapped 模式，故用 s_xspi2_mutex 与 task4 的 Flash 擦写互斥。
 */
void InferTask(void *argument)
{
  (void)argument;

  for (;;) {
    uint8_t slot;
    if (xQueueReceive(inferQueue, &slot, portMAX_DELAY) != pdTRUE) {
      continue;
    }
    frame_job_t *job = &s_jobs[slot];
    uint32_t infer_ms = 0u;
    int rc;

    (void)xSemaphoreTake(s_xspi2_mutex, portMAX_DELAY);
    rc = AI_RunInference(slot_pool[slot], &infer_ms);
    (void)xSemaphoreGive(s_xspi2_mutex);
    /* 主动让出 CPU：释放锁后立刻让等待写 Flash 的 LogTask 拿到锁。
     * 否则 InferTask 会在下一帧立即重新抢到刚释放的互斥锁，LogTask 永远
     * 等不到（同优先级下也不会被抢占，直到时间片用完，但 1.8s 推理期间
     * 它一直卡在 xSemaphoreTake 里同样拿不到锁）。 */
    taskYIELD();

    job->infer_ms = infer_ms;
    job->infer_rc = rc;
    job->ndet     = 0u;

    if (rc == 0) {
      od_pp_outBuffer_t det_src[APP_RING_MAX_DET];
      uint32_t nd = AI_GetDetections(det_src, APP_RING_MAX_DET, 0.5f);
      job->ndet = app_ring_pack_dets(det_src, nd, job->det, APP_RING_MAX_DET);
    }

    /* 日志节流：前 5 帧 + 每 10 帧 + 失败必打 */
    if ((job->seq <= 5u) || ((job->seq % 10u) == 0u) || (rc != 0)) {
      printf("[INFER] seq=%lu infer=%lums det=%lu rc=%d\r\n",
             (unsigned long)job->seq, (unsigned long)infer_ms,
             (unsigned long)job->ndet, rc);
    }
    job_finish(slot);
  }
}

/**
 * @brief  task4 日志任务（最低优先级）：等 task2/3 汇合后写 Flash。
 *         写 Flash 前取 s_xspi2_mutex（与 task3 推理的权重 XIP 互斥），
 *         写完归还 JPEG 缓冲给 task2。
 */
void LogTask(void *argument)
{
  (void)argument;

  for (;;) {
    log_item_t item;
    if (xQueueReceive(logQueue, &item, portMAX_DELAY) != pdTRUE) {
      continue;
    }

#if (APP_STORAGE_BACKEND == APP_STORAGE_FLASH)
    {
      uint32_t prev_fevict = app_flash_ctrl()->total_evicted;
      uint32_t fsec = 0u, flen = 0u;
      int frc;

      (void)xSemaphoreTake(s_xspi2_mutex, portMAX_DELAY);
      frc = app_flash_append(item.seq, item.ts_ms, item.det, item.ndet,
                             item.jpeg, item.jpeg_len, &fsec, &flen);
      (void)xSemaphoreGive(s_xspi2_mutex);
      taskYIELD();   /* 写完后让等锁的 InferTask 及时继续 */

      const app_flash_ctrl_t *fc = app_flash_ctrl();
      if (frc == APP_FLASH_OK) {
        /* 日志节流：前 5 条 + 每 10 条 + 发生覆盖回收时打印 */
        if ((fc->total_records <= 5u) ||
            ((fc->total_records % 10u) == 0u) ||
            (fc->total_evicted != prev_fevict)) {
          printf("[FLASH] #%lu seq=%lu sec=%lu sectors=%lu len=%lu used=%lu/%lu cnt=%lu evict=%lu fail=%lu erase=%lums prog=%lums verify=%lums total=%lums\r\n",
                 (unsigned long)fc->total_records, (unsigned long)item.seq,
                 (unsigned long)fsec,
                 (unsigned long)(flen / APP_FLASH_SECTOR_SIZE),
                 (unsigned long)flen,
                 (unsigned long)fc->used_sectors,
                 (unsigned long)fc->total_sectors,
                 (unsigned long)fc->count,
                 (unsigned long)fc->total_evicted,
                 (unsigned long)fc->total_failed,
                 (unsigned long)fc->last_erase_ms,
                 (unsigned long)fc->last_prog_ms,
                 (unsigned long)fc->last_verify_ms,
                 (unsigned long)fc->last_total_ms);
        }
      } else {
        printf("[FLASH] append FAIL rc=%d seq=%lu jpeg=%lu fail=%lu drop=%lu\r\n",
               frc, (unsigned long)item.seq, (unsigned long)item.jpeg_len,
               (unsigned long)fc->total_failed,
               (unsigned long)fc->total_dropped);
      }
    }
#else
    {
      uint32_t prev_evicted = app_ring_ctrl()->total_evicted;
      uint32_t roff = 0u, rlen = 0u;
      int rrc = app_ring_append_jpeg(item.seq, item.ts_ms, item.det, item.ndet,
                                     item.jpeg, item.jpeg_len, &roff, &rlen);
      const app_ring_ctrl_t *c = app_ring_ctrl();

      if (rrc == APP_RING_OK) {
        if ((c->total_records <= 5u) || ((c->total_records % 10u) == 0u) ||
            (c->total_evicted != prev_evicted)) {
          printf("[RING] #%lu seq=%lu ts=%lu jpeg=%lu det=%lu off=%lu len=%lu used=%lu/%lu cnt=%lu evict=%lu wrap=%lu\r\n",
                 (unsigned long)c->total_records, (unsigned long)item.seq,
                 (unsigned long)item.ts_ms, (unsigned long)item.jpeg_len,
                 (unsigned long)item.ndet, (unsigned long)roff, (unsigned long)rlen,
                 (unsigned long)c->used, (unsigned long)APP_RING_DATA_SIZE,
                 (unsigned long)c->count, (unsigned long)c->total_evicted,
                 (unsigned long)c->wrapped);
        }
      } else {
        printf("[RING] append FAIL rc=%d seq=%lu jpeg=%lu dropped=%lu\r\n",
               rrc, (unsigned long)item.seq, (unsigned long)item.jpeg_len,
               (unsigned long)c->total_dropped);
      }
    }
#endif

    /* 归还 JPEG 缓冲给 task2 */
    if (item.jpeg != NULL) {
      uint8_t idx = item.jpeg_idx;
      (void)xQueueSend(jpegFreeQueue, &idx, 0);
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
  freeQueue     = xQueueCreate(SLOT_N, sizeof(frame_item_t));
  readyQueue    = xQueueCreate(SLOT_N, sizeof(frame_item_t));
  compressQueue = xQueueCreate(SLOT_N, sizeof(uint8_t));
  inferQueue    = xQueueCreate(SLOT_N, sizeof(uint8_t));
  logQueue      = xQueueCreate(JPEG_LOG_BUFS, sizeof(log_item_t));
  jpegFreeQueue = xQueueCreate(JPEG_LOG_BUFS, sizeof(uint8_t));
  s_xspi2_mutex = xSemaphoreCreateMutex();

  /* 防御：队列/互斥锁创建失败（heap 不足）必须暴露，不能带 NULL 句柄继续运行，
   * 否则后续中断回调 xQueueSendFromISR(NULL) 会 HardFault。
   * 注意：此阶段调度器未启动，不能用 while 重试（创建失败不会自愈），
   * 只能打印错误并停机。 */
  if ((freeQueue == NULL) || (readyQueue == NULL) ||
      (compressQueue == NULL) || (inferQueue == NULL) ||
      (logQueue == NULL) || (jpegFreeQueue == NULL) ||
      (s_xspi2_mutex == NULL)) {
    printf("[FATAL] queue/mutex create failed: free=%p ready=%p comp=%p inf=%p log=%p jpg=%p mtx=%p\r\n",
           (void *)freeQueue, (void *)readyQueue, (void *)compressQueue,
           (void *)inferQueue, (void *)logQueue, (void *)jpegFreeQueue,
           (void *)s_xspi2_mutex);
    Error_Handler();
  }

  /* 槽池：frame_buffer0 起的 SLOT_N 个连续帧缓冲 */
  for (uint8_t i = 0; i < SLOT_N; i++) {
    slot_pool[i] = frame_buffer0 + (uint32_t)i * FRAME_BYTES;
    frame_item_t it = { .slot = i, .seq = 0u, .ts_ms = 0u };
    xQueueSend(freeQueue, &it, 0);
  }

  /* JPEG 日志缓冲池：3 块，全部标为空闲（HyperRAM，见 JPEG_POOL_BASE 说明） */
  for (uint8_t i = 0; i < JPEG_LOG_BUFS; i++) {
    (void)xQueueSend(jpegFreeQueue, &i, 0);
  }

#if (APP_STORAGE_BACKEND == APP_STORAGE_FLASH)
  /* NOR Flash 环形日志：XSPI2 32 MB @ 0x72000000；扫描已有记录重建游标并
   * 恢复 memory-mapped 模式，保证后续 NPU 权重 XIP 读取不受影响。 */
  if (app_flash_init() != APP_FLASH_OK) {
    printf("[FLASH] init failed\r\n");
  }
#else
  /* HyperRAM 环形日志：紧随帧槽之后的 1.3 MB 区域（见 app_ring.h） */
  if (app_ring_init() != APP_RING_OK) {
    printf("[RING] init failed\r\n");
  }
#endif
  /* USER CODE END RTOS_QUEUES */

  /* creation of defaultTask */
  // defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* AIInitTask 优先创建：虽然 osThreadNew 只是注册任务、真正调度在 osKernelStart
   * 之后，但其优先级高于 camera/compress/infer/log，调度器一启动就会最先执行
   * NPU OSAL 初始化，确保后续推理任务（InferTask -> AI_RunInference）在 OSAL
   * 就绪后才跑。 */
#if APP_INFER_ENABLE
  aiInitTaskHandle  = osThreadNew(AIInitTask,   NULL, &aiInitTask_attributes);
#endif
  /* 视觉/日志链路（fork-join）：
   *   task1 CameraTask   : 采集分发（DCMIPP 中断入 readyQueue）
   *   task2 CompressTask : JPEG 压缩 -> HyperRAM 日志缓冲池
   *   task3 InferTask    : SSD 推理 + 后处理（仅 APP_INFER_ENABLE=1 时创建）
   *   task4 LogTask      : 汇合后写 NOR Flash 环形日志
   * ManualDemoTask 仅在 APP_FLIGHT_ENABLE=1 时创建；=0 时不初始化 CF/UART7 链路，
   * N6 只做采集记录，不向飞控发任何 setpoint（无人机由 cfclient 手动飞）。 */
  cameraTaskHandle   = osThreadNew(CameraTask,   NULL, &cameraTask_attributes);
  compressTaskHandle = osThreadNew(CompressTask, NULL, &compressTask_attributes);
#if APP_INFER_ENABLE
  inferTaskHandle    = osThreadNew(InferTask,    NULL, &inferTask_attributes);
#endif
  logTaskHandle      = osThreadNew(LogTask,      NULL, &logTask_attributes);
#if APP_FLIGHT_ENABLE
  manualDemoTaskHandle = osThreadNew(ManualDemoTask, NULL, &manualDemoTask_attributes);
#endif

  printf("[MODE] infer=%d flight=%d log_every_n=%u storage=%s\r\n",
         (int)APP_INFER_ENABLE, (int)APP_FLIGHT_ENABLE,
         (unsigned)APP_FLASH_LOG_EVERY_N,
#if (APP_STORAGE_BACKEND == APP_STORAGE_FLASH)
         "flash"
#else
         "ram"
#endif
         );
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
