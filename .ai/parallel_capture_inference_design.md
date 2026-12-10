# 图像采集 / NPU 推理并行化设计文档

> 状态：设计稿（未改代码；关键决策已确认，见 0 节）
> 目标：将「图像采集+预处理」与「NPU 推理+后处理」拆成两个 FreeRTOS task，通过「共享内存 + 队列」组成生产者-消费者流水线。
> 前置结论：**现有测试验证机制需要调整**（详见第 4 节）。

## 0. 已确认的决策（2026-12-09 最终版）

| 决策点 | 结论 |
|---|---|
| 采集模式 | **连续模式** `DCMIPP_MODE_CONTINUOUS`（已是现状，封装进 CameraTask） |
| 双缓冲 | **软件换址（方案 B）**：不用硬件 DBM，单 buffer 模式 + 中断里动态写 `P1PPM0AR1` |
| 换址时机 | **VSYNC 中断**（帧开始前换下一帧地址，避免与写入竞态） |
| 队列存什么 | **`frame_item_t`（槽索引 + 帧序号 seq）**——固定缓冲区池 `slot_pool[N]`，零拷贝 |
| 槽数 N | **5**（1 正在写 + 1 已完成 + 3 缓冲余量，抗采集>推理的背压） |
| img_crop 归属 | **InferenceTask**（消费者侧，原始帧入队，crop 直接写 `buffer_in`） |
| NPU 等待 | **改信号量阻塞**（切 `LL_ATON_OSAL_FREERTOS`） |
| 完成队列 | **覆盖式**（固定长度 1，只留最新一帧结果，每次输出推理时延） |
| 垃圾回收 | **针对"采集快、推理慢"**：freeQueue 空时丢弃 readyQueue 最老未推理帧，**清到水位线**（seq 仅日志诊断用） |
| 三段计时 | **每 task 局部计时**（infer 段靠 OSAL 的 `vTaskSuspendAll` 天然不被抢占；pre/post 各自读 DWT） |
| 日志内容 | 只保留**推理时间 / 推理结果 / 推理输入（buffer_in 地址+大小）**；去掉 `[PP]` 诊断与 FILL 探针 |

> 关键澄清：HAL 的 `DoubleBufferStart` 是"两个固定地址硬件 ping-pong"，不支持动态换址。
> 我们选**方案 B**：继续单 buffer `CMW_CAMERA_Start`，在 VSYNC 中断里把 `P1PPM0AR1` 写成
> 空闲队列里新取槽的地址。`HAL_DCMIPP_PIPE_VsyncEventCallback` 是 `__weak`，需自实现。

---

## 1. 现状梳理（串行）

### 1.1 运行位置

当前整条 AI 流水线在 **FreeRTOS 启动之前**（裸机阶段）串行跑完：

```
main.c
  ├─ CMW_CAMERA_Init
  ├─ CMW_CAMERA_Start(..., DCMIPP_MODE_CONTINUOUS)   ← 已是连续模式（单 buffer frame_buffer0）
  ├─ SCB_InvalidateDCache(frame_buffer0)
  └─ MX_X_CUBE_AI_Process()          ← 单线程串行
        内部 do-while：
          acquire_and_process_data()  → img_crop 预处理（从 frame_buffer0 读）
          LL_ATON_RT_RunEpochBlock()  → NPU 推理（WFE 忙等）
          post_process()              → SSD 后处理 + 打印
随后才 osKernelInitialize() → MX_FREERTOS_Init() → osKernelStart()
```

`defaultTask` 目前是空转（`osDelay(1)`）。

### 1.2 关键约束（已核实）

| 项 | 现状 |
|---|---|
| 采集 | DCMIPP PIPE1，`CMW_CAMERA_Start(..., DCMIPP_MODE_CONTINUOUS)`，单 buffer `frame_buffer0` @ `0x90500000`（MPU region 7，**non-cacheable**，DMA 无需 cache 维护） |
| 帧尺寸 | `FRAME_W=804`，`FRAME_H=704`，`BYTES_PER_PIXEL=1`，`FRAME_PITCH=832`，`FRAME_BYTES=832×704≈586KB` |
| 模型输入 | `buffer_in`（AXI SRAM 激活池内），256×256×3 int8，CPU 写后需 `SCB_CleanDCache_by_Addr` |
| NPU 等待 | `LL_ATON_OSAL_WFE()` 当前展开为裸机 `__WFE()` 忙等 |
| OSAL | 工程内置 `LL_ATON_OSAL_FREERTOS` 变体（`ll_aton_osal_freertos.c`，信号量阻塞等待），当前未被启用 |
| FreeRTOS | `configTOTAL_HEAP_SIZE=32768`，`configTICK_RATE_HZ=1000`，`configUSE_COUNTING_SEMAPHORES=1`，`configCHECK_FOR_STACK_OVERFLOW=2` |
| 计时 | 全局 `DWT->CYCCNT`（HCLK 周期），`pre/infer/post` 三段在**同一个线程**内用 `t0..t3` 相减 |

### 1.3 现有时序（串行一帧）

```
[采集 DMA 写 frame_buffer0] → img_crop → [CleanDCache] → [NPU 推理(CPU 在 WFE 等待)] → 后处理 → 打印
|<--------- pre ---------->|            |<-------- infer -------->|<--- post --->|
```

单帧总耗时 ≈ pre + infer + post。CPU 在 NPU 推理期间处于 WFE 等待，**这段时间 CPU 完全空闲**——这正是并行化要回收的时间。

---

## 2. 目标架构（并行流水线）

### 2.1 两个 Task + 中断

```
DCMIPP 连续模式（硬件持续采集，地址由软件在 VSYNC 里换）
   │
   │  P1PPM0AR1 = 当前写入地址（软件换址）
   ▼
[VSYNC 中断] 每帧开始前：从 freeQueue 取一个新槽 → 写 P1PPM0AR1
[FrameEvent 中断] 每帧完成：把"刚完成的槽" → 入 readyQueue
                                              │
   ┌───────────────────────────┐              ▼
   │ CameraTask（封装采集）     │      ┌─────────────────────────┐
   │  负责采集初始化/启停       │      │ InferenceTask（推理）     │
   │  主循环：等完成通知        │      │  取 readyQueue 槽         │
   │    → 把完成槽入 readyQueue │      │  img_crop → buffer_in    │
   │    → 继续                 │      │  CleanDCache             │
   └───────────────────────────┘      │  NPU 推理（信号量阻塞）   │
                                      │  post_process            │
                                      │  结果写入完成队列（覆盖式）│
                                      │  打印推理时延             │
                                      │  槽归还 freeQueue         │
                                      └─────────────────────────┘
```

> 换址细节（你已确认）：软件换址，在 **VSYNC 中断**里做，而非 FrameEvent。
> 时序：VSYNC（帧开始）时旧帧已写完、新帧还没写，此时把 `P1PPM0AR1` 换成新槽最安全。
> 上一帧"完成"用 FrameEvent 或 VSYNC 都可判定——因为 VSYNC 到来即意味着上一帧已完整落盘。

### 2.2 共享内存：固定槽池

```
slot_pool[N]     每槽 FRAME_BYTES(≈586KB)，N 建议 3~4（双缓冲 in1/in2 占用 + 1~2 个缓冲余量）
  ├─ slot[0]  ← DCMIPP 可写、CPU 可读（non-cacheable）
  ├─ slot[1]
  ├─ slot[2]
  └─ ...
```

- 槽池 32 字节对齐、放 non-cacheable 区（延续 `frame_buffer0` 的 MPU region 7），DMA 写 / CPU 读无需 cache 维护。
- **N = 5（已定）**：1 正在写 + 1 已完成 + 3 缓冲余量，足以吸收"采集 > 推理"的短时背压，减少垃圾回收触发频率。

### 2.3 队列（存 frame_item_t：槽索引 + 帧序号）

```
freeQueue   空闲槽队列     长度 N，初始装满
readyQueue  就绪帧队列     长度 N，初始空（已采集完成、排队等推理的帧）
doneQueue   完成队列（覆盖式）长度 1，只留最新一帧结果
```

队列 item 类型：

```c
typedef struct {
  uint8_t  slot;      /* 槽索引 */
  uint32_t seq;       /* 全局帧序号（单调递增，采集时打上，日志诊断用）*/
} frame_item_t;
```

- **VSYNC 中断**：从 freeQueue 取一个槽 `idx`，把 `slot_pool[idx]` 地址写进 `P1PPM0AR1`（即"换址"），并给该帧打上 `seq = ++global_seq`。
- **FrameEvent 中断**：把"刚完成的槽 + 其 seq"入 readyQueue。
- **InferenceTask**：`xQueueReceive(readyQueue)` → 推理 → 结果覆盖写 doneQueue → 槽归还 freeQueue。
- **垃圾回收**（针对"采集快、推理慢"）：freeQueue 空（无空闲槽换址）时，从 readyQueue **头部**丢弃最老未推理的帧（FIFO 队头 = 最早入队 = 最老），**清到水位线**（直到 freeQueue 有 ≥2 个空闲槽），保证采集不中断。
  - 序号 `seq` 仅用于**日志诊断**：打印"回收了哪一帧、丢了哪几帧"，不参与定位（因为 readyQueue 天然按 seq 升序，队头即最老）。
  - **doneQueue 不涉及回收**：只是覆盖式写最新结果，旧结果直接覆盖。

---

## 3. 伪代码（示意，非最终实现）

### 3.1 初始化（FreeRTOS 对象创建，在 `MX_FREERTOS_Init` 内）

```c
#define SLOT_N 5                      /* 1 正在写 + 1 已完成 + 3 缓冲余量 */
#define FREE_LOW_WATERMARK 2          /* 垃圾回收水位线：freeQueue 至少留 2 个空闲槽 */

/* 槽池：non-cacheable、32B 对齐 */
static uint8_t slot_pool[SLOT_N][FRAME_BYTES] __attribute__((aligned(32)));

typedef struct {
  uint8_t  slot;      /* 槽索引 */
  uint32_t seq;       /* 全局帧序号（单调递增，日志诊断用）*/
} frame_item_t;

static QueueHandle_t freeQueue, readyQueue, doneQueue;
static SemaphoreHandle_t frameDoneSem;   /* FrameEvent 中断 → 唤醒 CameraTask */
static volatile uint32_t global_seq = 0; /* 采集侧递增的全局帧序号 */

void MX_FREERTOS_Init(void) {
  freeQueue   = xQueueCreate(SLOT_N, sizeof(frame_item_t));
  readyQueue  = xQueueCreate(SLOT_N, sizeof(frame_item_t));
  doneQueue   = xQueueCreate(1,      sizeof(detection_result_t)); /* 覆盖式：容量 1 */
  frameDoneSem = xSemaphoreCreateCounting(SLOT_N, 0);

  for (uint8_t i = 0; i < SLOT_N; i++) {
    frame_item_t it = { .slot = i, .seq = 0 };
    xQueueSend(freeQueue, &it, 0);      /* 初始全部空闲 */
  }

  osThreadNew(CameraTask,    NULL, &cameraTask_attr);
  osThreadNew(InferenceTask, NULL, &inferenceTask_attr);
}
```

### 3.2 CameraTask（封装采集 + 换址调度）

```c
void CameraTask(void *arg) {
  /* 启动 DCMIPP 连续模式，首帧先写一个空闲槽（后续由 VSYNC 换址）*/
  frame_item_t in1;
  xQueueReceive(freeQueue, &in1, portMAX_DELAY);
  cur_write_idx = in1.slot;   /* 记录当前 DMA 写入槽 */
  CMW_CAMERA_Start(DCMIPP_PIPE1, slot_pool[in1.slot], DCMIPP_MODE_CONTINUOUS);

  for (;;) {
    /* 等 FrameEvent 中断通知（回调里 xSemaphoreGiveFromISR）*/
    xSemaphoreTake(frameDoneSem, portMAX_DELAY);

    /* 刚完成的帧入 readyQueue（last_completed 由 VSYNC 中断更新，含槽+seq）*/
    frame_item_t done = last_completed;
    xQueueSend(readyQueue, &done, portMAX_DELAY);
  }
}
```

### 3.3 VSYNC 中断（软件换址 + 垃圾回收，核心）

```c
/* 重实现 HAL 弱函数 HAL_DCMIPP_PIPE_VsyncEventCallback */
void HAL_DCMIPP_PIPE_VsyncEventCallback(DCMIPP_HandleTypeDef *h, uint32_t pipe) {
  BaseType_t xWoken = pdFALSE;
  frame_item_t new_it;

  /* 上一帧刚写完（VSYNC 到来 = 上一帧完整落盘），记录其槽 + 序号 */
  last_completed.slot = cur_write_idx;
  last_completed.seq  = global_seq;    /* 该帧在采集侧打的序号 */

  /* 从空闲队列取新槽；空则垃圾回收（采集快、推理慢的场景）*/
  if (xQueueReceiveFromISR(freeQueue, &new_it, &xWoken) != pdTRUE) {
    /* 清到水位线：循环丢弃 readyQueue 最老帧，直到 freeQueue 有足够余量 */
    frame_item_t victim;
    while (uxQueueMessagesWaitingFromISR(freeQueue) < FREE_LOW_WATERMARK) {
      if (xQueueReceiveFromISR(readyQueue, &victim, &xWoken) != pdTRUE)
        break;   /* readyQueue 也空，无帧可回收 */
      printf("[GC] drop frame seq=%lu slot=%u (capture > inference)\r\n",
             (unsigned long)victim.seq, victim.slot);
    }
    /* 回收到水位线后，从 freeQueue 取一个新槽 */
    if (xQueueReceiveFromISR(freeQueue, &new_it, &xWoken) != pdTRUE)
      new_it.slot = cur_write_idx;   /* 极端兜底：覆盖旧帧，避免写野地址 */
  }

  /* 给新帧打序号 */
  new_it.seq = ++global_seq;

  /* 换址：单 buffer 模式直接写 P1PPM0AR1 */
  WRITE_REG(h->Instance->P1PPM0AR1, (uint32_t)&slot_pool[new_it.slot]);
  cur_write_idx = new_it.slot;

  portYIELD_FROM_ISR(xWoken);
}
```

> 注意：垃圾回收放在 VSYNC 中断里做，是因为此时"无空闲槽换址"的窘迫才真正发生。
> 但中断里做 `while` 循环 + printf 有风险（耗时、重入）。更稳妥的做法见 3.6 的说明
> ——把回收动作挪到 CameraTask（task 上下文）执行，VSYNC 只置一个"需要回收"标志。

### 3.4 FrameEvent 中断（帧完成 → 唤醒 CameraTask）

```c
/* 重实现 HAL 弱函数 HAL_DCMIPP_PIPE_FrameEventCallback */
void HAL_DCMIPP_PIPE_FrameEventCallback(DCMIPP_HandleTypeDef *h, uint32_t pipe) {
  BaseType_t xWoken = pdFALSE;
  xSemaphoreGiveFromISR(frameDoneSem, &xWoken);
  portYIELD_FROM_ISR(xWoken);
}
```

> 分工：`last_completed` 在 VSYNC 里更新；FrameEvent 只唤醒 CameraTask，
> CameraTask 醒来后把 `last_completed` 入 readyQueue，避免中断里做太多事。

### 3.5 InferenceTask（推理 + 覆盖式结果输出）

```c
void InferenceTask(void *arg) {
  frame_item_t it;
  for (;;) {
    if (xQueueReceive(readyQueue, &it, portMAX_DELAY) != pdTRUE)
      continue;

    uint8_t *src = slot_pool[it.slot];

    /* pre：img_crop + CleanDCache */
    img_crop(src, buffer_in, FRAME_W, FRAME_H, BYTES_PER_PIXEL,
             AI_MODEL_INPUT_W, AI_MODEL_INPUT_H, AI_MODEL_INPUT_BPP, IMG_SRC_FMT_M8G8);
    SCB_CleanDCache_by_Addr((uint32_t*)buffer_in, LL_ATON_DEFAULT_IN_1_SIZE_BYTES);

    /* infer：NPU 推理（OSAL FREERTOS 下阻塞等待，让出 CPU）*/
    LL_ATON_RT_Reset_Network(&NN_Instance_Default);
    do {
      ll_aton_rt_ret = LL_ATON_RT_RunEpochBlock(&NN_Instance_Default);
      if (ll_aton_rt_ret == LL_ATON_RT_WFE)
        LL_ATON_OSAL_WFE();   /* = aton_osal_freertos_wfe() 阻塞等待 */
    } while (ll_aton_rt_ret != LL_ATON_RT_DONE);

    /* post：后处理 */
    post_process();

    /* 覆盖式结果输出：doneQueue 容量 1，覆盖写最新（doneQueue 不涉及回收）*/
    detection_result_t result = build_result(it.seq);   /* 打包 detections + 时延 + 序号 */
    xQueueOverwrite(doneQueue, &result);

    /* ---- 只打印三个关键项（去掉 [PP] 诊断 / FILL 探针）---- */
    /* ① 推理时间 */
    printf("[INFER] seq=%lu infer=%lu ms\r\n",
           (unsigned long)it.seq, (unsigned long)infer_ms);
    /* ② 推理输入：地址 + 大小（供 core dump 抓图像）*/
    printf("[IN   ] seq=%lu in_addr=0x%08lX in_size=%u B\r\n",
           (unsigned long)it.seq,
           (unsigned long)(uint32_t)buffer_in,
           (unsigned)LL_ATON_DEFAULT_IN_1_SIZE_BYTES);
    /* ③ 推理结果：detections（post_process 内部已打印，或在此输出）*/

    /* 槽归还空闲队列 */
    frame_item_t back = { .slot = it.slot, .seq = it.seq };
    xQueueSend(freeQueue, &back, portMAX_DELAY);
  }
}
```

### 3.6 垃圾回收的稳妥位置（建议）

中断里做 `while` + `printf` 有重入/耗时风险，更稳妥的是：**VSYNC 只置标志，回收挪到 CameraTask 执行**：

```c
/* VSYNC 里： */
if (freeQueue 空) { gc_needed = 1; xWoken = 1; }  /* 仅置标志，不做事 */

/* CameraTask 主循环醒来后： */
if (gc_needed) {
  gc_needed = 0;
  while (uxQueueMessagesWaiting(freeQueue) < FREE_LOW_WATERMARK) {
    frame_item_t victim;
    if (xQueueReceive(readyQueue, &victim, 0) != pdTRUE) break;
    printf("[GC] drop frame seq=%lu slot=%u\r\n", ...);
    frame_item_t back = { .slot = victim.slot, .seq = victim.seq };
    xQueueSend(freeQueue, &back, 0);
  }
}
```

> 这样把"清到水位线"的循环 + 打印放到 task 上下文，中断只负责快速置标志，更安全。

---

## 4. 现有测试验证机制 —— 需要调整（结论）

**结论：需要调整，不能原样沿用。**

### 4.1 三段计时：加锁不解决问题，改用"每 task 局部计时"

**关于"加锁保证"的回答：加锁不能解决 DWT 三段计时的问题，不建议。**

- DWT->CYCCNT 是**硬件全局计数器**。加锁（互斥量/临界区）只能保证"读计数器的那个瞬间不被抢占打断"，但**拦不住两次读取之间被另一个 task 抢占**：InferenceTask 读 `t0` → 被 CameraTask 抢占跑 5ms → 读 `t1`，这 5ms 照样被算进 infer 段。
- 更关键的是：**切到 `LL_ATON_OSAL_FREERTOS` 后，NPU 推理期间调度器本身会被挂起**——`ll_aton_osal_freertos.h` 里 `_DisablePreemption_()` = `vTaskSuspendAll()`。也就是说 **infer 段天然不会被 CameraTask 抢占**，无需加锁。

**采用方案：每 task 局部计时**（已确认）：

```c
/* InferenceTask 内 */
uint32_t pre_t0 = DWT->CYCCNT;
img_crop(...);  SCB_CleanDCache(...);
uint32_t pre_t1 = DWT->CYCCNT;               // pre 耗时（可能被抢占，但不含 infer 等待）

uint32_t inf_t0 = DWT->CYCCNT;
LL_ATON_RT_RunEpochBlock(...);               // OSAL 内部 vTaskSuspendAll，此段不被抢占
uint32_t inf_t1 = DWT->CYCCNT;               // infer 耗时 = 纯 NPU + WFE 等待，可信

uint32_t pst_t0 = DWT->CYCCNT;
post_process();
uint32_t pst_t1 = DWT->CYCCNT;               // post 耗时
```

- infer 段因 `vTaskSuspendAll` 而不被抢占，计时可信；pre/post 段即使被抢占，也只是"含调度开销"，不影响诊断价值。
- 若想彻底消除 pre/post 的抢占干扰，可对这两段加 `vTaskSuspendAll`/`xTaskResumeAll`（短临界区，代价小），但非必需。

### 4.2 AI 流程必须从"裸机阶段"后移到"调度器之后"

- 现状：`MX_X_CUBE_AI_Process()` 在 `osKernelStart()` **之前**同步执行。
- 并行后：这条流水线要变成两个 task 的入口，必须**整体移到 FreeRTOS 调度启动之后**，即：
  - 删除 `main.c` 里裸机阶段对 `MX_X_CUBE_AI_Process()` 的调用；
  - 采集初始化保留在裸机阶段（`CMW_CAMERA_Init` 仍可），采集启动移入 CameraTask；
  - 推理逻辑拆进 InferenceTask。
  - 这是**结构性变更**，不是挪几行。

### 4.3 WFE 忙等必须换成阻塞等待

- 现状：`LL_ATON_OSAL_WFE()` = `__WFE()` 忙等，CPU 空转但**不让出**。
- 并行后：若不改，InferenceTask 在等 NPU 时会一直占着 CPU，CameraTask 无法运行，**并行名存实亡**。
- **调整方案**：切换到 `LL_ATON_OSAL_FREERTOS`（工程已内置 `ll_aton_osal_freertos.c`，内部用信号量 `aton_osal_freertos_wfe()` 阻塞等待 NPU 中断，`aton_osal_freertos_signal_event()` 由 NPU IRQ 唤醒）。需要在构建宏里把 `LL_ATON_OSAL` 从 `BARE_METAL` 改为 `FREERTOS`，并确认 NPU 中断向量/优先级正确接线。

### 4.4 日志内容：只保留三个关键项（已确认）

**去掉** `[PP]` 逐帧 raw32 打印、`AI_OUTPUT_FILL_PROBE`（0xA5A5A5A5 探针）、`AI_EPOCH_TRACE` 这些诊断噪音。**只保留用户关心的三项**：

| 关键项 | 内容 | 打印位置 |
|---|---|---|
| **推理时间** | 每帧 infer 耗时（ms）+ pre/post 可选 | InferenceTask，infer 结束即打 |
| **推理结果** | detections（cls/conf/bbox） | InferenceTask，post_process 后打 |
| **推理输入** | `buffer_in` 地址 + 字节大小（256×256×3=196608B） | InferenceTask，每帧打，供 core dump 抓图像 |

推理输入打印示例（供 core dump 定位图像数据）：

```c
/* buffer_in 地址固定（激活池内），每帧打印便于按 seq 对应 core dump */
printf("[IN ] seq=%lu in_addr=0x%08lX in_size=%u B (256x256x3)\r\n",
       (unsigned long)it.seq,
       (unsigned long)(uint32_t)buffer_in,
       (unsigned)LL_ATON_DEFAULT_IN_1_SIZE_BYTES);
```

> 说明：`buffer_in` 是模型输入激活池地址（`MX_X_CUBE_AI_Init` 里已打印过一次），
> 但并行后每帧的输入是不同原始帧 crop 而来，打印 seq + 地址 + 大小，
> 便于在 core dump 时按 `in_addr` 起始地址 + `in_size` 长度把图像数据抓出来。

### 4.5 验证指标（并行后）

串行时"总时间 = pre+infer+post"成立；并行后这个等式**不再成立**（三段 overlap）。核心指标：

| 指标 | 含义 | 采集方式 |
|---|---|---|
| 推理时间（重点） | 每帧 infer 耗时 | 4.1 的每 task 局部计时 |
| 推理结果 | detections | post_process 输出 |
| 推理输入 | buffer_in 地址+大小 | 每帧打印 |
| 帧率 / 吞吐 | 单位时间处理帧数 | InferenceTask 内计数 ÷ 时间窗 |
| 丢帧 / GC 计数 | 垃圾回收丢了几帧 | `[GC]` 日志 + 计数器 |

---

## 5. 缓存一致性责任划分（并发后必须明确）

| 数据 | 属性 | 写方 | 维护动作 |
|---|---|---|---|
| `slot_pool[idx]` | non-cacheable（建议延续 region 7） | DCMIPP DMA 写 / CPU 读 | **无需维护**（推荐，最简单） |
| `buffer_in`（模型输入） | cacheable（AXI SRAM） | CPU（InferenceTask）写 / NPU 读 | InferenceTask 写后 `SCB_CleanDCache_by_Addr` |
| `buffer_out`（模型输出） | cacheable | NPU 写 / CPU（后处理）读 | 后处理前 `SCB_InvalidateDCache_by_Addr`（当前代码靠 RISAF 配置规避，需复核在 task 环境下仍成立） |

> 关键点：把槽池放在 non-cacheable 区，能直接消除"采集侧 DMA 写 / 推理侧 CPU 读"这对最难搞的并发 cache 一致性问题。这正是当前 `frame_buffer0` 已经采用的做法，建议直接延续。

---

## 6. 建议实施顺序

1. **确认构建宏**：定位 `LL_ATON_OSAL` 的 `-D` 注入点（当前 BARE_METAL），切到 FREERTOS。
2. **定槽池内存**：`SLOT_N`（建议 3），槽池放 non-cacheable 区（延续 region 7），32B 对齐。
3. **重写数据流**：main.c 移除裸机 `MX_X_CUBE_AI_Process()` 与暖机循环；`MX_FREERTOS_Init` 创建 3 队列 + 计数信号量 + 双 task；把 `acquire_and_process_data` / 推理 / `post_process` 拆进 InferenceTask。
4. **实现 VSYNC/FrameEvent 回调**：重实现 `HAL_DCMIPP_PIPE_VsyncEventCallback`（软件换址 + 垃圾回收）与 `HAL_DCMIPP_PIPE_FrameEventCallback`（唤醒 CameraTask）。
5. **改 OSAL 为 FREERTOS**：让 NPU 等待变阻塞，释放 CPU。
6. **重做验证机制**：按 4.5 新指标重写计时与统计，关闭逐帧诊断打印；完成队列覆盖式输出 + 打印推理时延。
7. **分阶段验证**：先单帧正确性（走一次 task 路径）→ 并行吞吐/无竞态 → 背压/垃圾回收行为。

---

## 7. 开放问题状态

| 问题 | 状态 |
|---|---|
| 采集模式 | ✅ 连续模式（封装进 CameraTask） |
| 双缓冲换址 | ✅ 软件换址（方案 B），VSYNC 中断写 `P1PPM0AR1` |
| 队列存什么 | ✅ `frame_item_t`（槽索引 + 帧序号 seq），固定槽池 + 零拷贝 |
| img_crop 归属 | ✅ InferenceTask（消费者侧） |
| NPU 等待 | ✅ 切 `LL_ATON_OSAL_FREERTOS` 信号量阻塞 |
| 完成队列 | ✅ 覆盖式，容量 1，输出推理时延（不涉及回收） |
| 垃圾回收 | ✅ 针对"采集>推理"：freeQueue 空时丢弃 readyQueue 最老帧，清到水位线；seq 仅日志诊断 |
| 最老帧判定 | ✅ seq 单调递增，readyQueue FIFO 队头即最老（FreeRTOS queue，不随机删除） |
| 槽数 N | ✅ 5（1 写 + 1 完成 + 3 余量） |
| 三段计时 | ✅ 每 task 局部计时（infer 段靠 OSAL 的 vTaskSuspendAll 不被抢占，不加锁） |
| 日志内容 | ✅ 只留推理时间 / 推理结果 / 推理输入（buffer_in 地址+大小），去 [PP]/FILL 探针 |

## 8. 待落地清单（下一步改代码时逐项做）

1. `app_freertos.h`：声明 `cameraTaskHandle` / `processTaskHandle` + `CameraTask` / `InferenceTask` 原型。
2. `app_freertos.c`：补齐两个 `osThreadNew(, ...)` 的空函数名、各自 `osThreadAttr_t`、task 函数体。
3. 3 队列 `freeQueue`/`readyQueue`/`doneQueue`（item 用 `frame_item_t`）+ `frameDoneSem` 计数信号量 + `slot_pool[5]` 槽池 + `global_seq` 创建与初始化。
4. 重实现 `HAL_DCMIPP_PIPE_VsyncEventCallback`（软件换址 + 打 seq + 置 GC 标志）与 `HAL_DCMIPP_PIPE_FrameEventCallback`（唤醒）。
5. 垃圾回收逻辑放 CameraTask（task 上下文，清到水位线），不在中断里做 while+printf。
6. `main.c`：移除裸机 `MX_X_CUBE_AI_Process()` 与暖机循环，把推理逻辑搬进 InferenceTask。
7. 构建宏 `LL_ATON_OSAL` 从 BARE_METAL 改 FREERTOS（CubeIDE `-D` 注入点）。
8. `app_x-cube-ai.c`：`acquire_and_process_data` 的源 buffer 改为 `slot_pool[idx]`；`post_process` 删掉 `[PP]` 诊断与 FILL 探针，只留 detections；`MX_X_CUBE_AI_Process` 的裸机循环移除。
9. 日志改为只打三关键项（推理时间 / 推理结果 / buffer_in 地址+大小），三段计时按 4.1 每 task 局部实现。
