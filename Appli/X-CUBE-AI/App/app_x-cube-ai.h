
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
#include "npu_cache.h"
#include "ll_aton_runtime.h"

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

/* 模型输入 buffer 地址（256x256x3 int8），供打印/core dump 使用 */
extern uint8_t *buffer_in;
/* USER CODE END includes */
#ifdef __cplusplus
}
#endif
#endif /*__STMicroelectronics_X-CUBE-AI_10_2_0_H */
