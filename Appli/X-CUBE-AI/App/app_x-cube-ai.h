
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __APP_AI_H
#define __APP_AI_H
#ifdef __cplusplus
extern "C" {
#endif
/**
  ******************************************************************************
  * @file    app_x-cube-ai.h
  * @author  X-CUBE-AI C code generator
  * @brief   AI entry function definitions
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
/* Includes ------------------------------------------------------------------*/
#include <stdbool.h>
#include "npu_cache.h"
#include "ll_aton_runtime.h"
#include "od_pp_output_if.h"

void MX_X_CUBE_AI_Init(void);
void MX_X_CUBE_AI_Process(void);

/* USER CODE BEGIN includes */
/* NPU 运行时/OSAL 初始化：必须在 FreeRTOS 调度器启动后调用（内部创建 FreeRTOS
 * 信号量）。由 app_freertos.c 的 AIInitTask 调用，完成后任务自删。 */
void MX_X_CUBE_AI_OSAL_Init(void);

/* 供 InferenceTask 调用：对一帧原始图像做 crop + NPU 推理 + 后处理。
 * frame    : 原始帧地址（M8G8, FRAME_W x FRAME_H, 1 B/px）
 * infer_ms : 输出 NPU 推理耗时(ms)。传 NULL 则不输出。
 * 返回 0 成功，负值失败。 */
int AI_RunInference(uint8_t *frame, uint32_t *infer_ms);

/* 读取最近一帧推理结果中置信度最高的检测（论文 Algorithm 1）。
 * 对每个 conf 在 [conf_threshold, 1.0] 且宽高 > 0 的检测取 conf 最大者。
 * out            : 输出检测（可为 NULL）
 * timestamp_ms   : 输出该帧推理完成时刻 HAL_GetTick（可为 NULL）
 * 返回 true 表示存在满足阈值的检测。 */
bool AI_GetBestDetection(od_pp_outBuffer_t *out, uint32_t *timestamp_ms, float conf_threshold);

/* 最近一帧推理的检测总数（NMS 后、截断到 SSD_MAX_BOXES）。 */
uint32_t AI_GetDetectionCount(void);

/* 最近一帧推理的检测快照（供日志/回放使用）。
 * 过滤规则：conf ∈ [conf_threshold, 1]、w/h > 0、class_index ∈ [1, SSD_NB_CLASSES-1]、
 * 坐标有限；按置信度降序最多返回 max_out 个（不做坐标裁剪）。
 * out / max_out : 输出数组与容量；返回实际写入个数。 */
uint32_t AI_GetDetections(od_pp_outBuffer_t *out, uint32_t max_out, float conf_threshold);

/* 最近一帧推理成功完成时刻 HAL_GetTick（无完成帧时为 0）。
 * 规划器用于判断视觉链路是否停滞（单帧推理约 3s）。 */
uint32_t AI_GetLastFrameTick(void);

/* 模型输入 buffer 地址（256x256x3 int8），供打印/core dump 使用 */
extern uint8_t *buffer_in;
/* USER CODE END includes */
#ifdef __cplusplus
}
#endif
#endif /*__STMicroelectronics_X-CUBE-AI_10_2_0_H */
