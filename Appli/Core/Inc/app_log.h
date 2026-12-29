/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_log.h
  * @brief   全局 printf 开关（SWV/ITM 调试输出）
  *
  * 用法：
  *   - 定义 APP_LOG_ENABLE_SWV ：printf 正常输出（经 _write -> ITM_SendChar，
  *     需要 ST-Link + STM32CubeIDE 的 SWV ITM Data Console 在接收）。
  *   - 注释掉 APP_LOG_ENABLE_SWV ：全工程 printf 预处理为空操作 ((void)0)，
  *     编译后 ELF 中不保留日志字符串，也不会在飞行（无调试器）时因 ITM
  *     FIFO 满而卡死。
  *
  * 注意：任何使用 printf 的 .c 文件都必须包含本头文件（放在 <stdio.h>
  *       之后包含也可以；头文件内部已先引入 stdio）。
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef APP_LOG_H
#define APP_LOG_H

#include <stdio.h>

/* ---- 总开关：飞行时注释掉；接 SWV 调试时打开 ---- */
/* 临时打开：JPEG 探测实验需要看 [JPEG] 行（测完/飞前请重新注释） */
#define APP_LOG_ENABLE_SWV

#ifndef APP_LOG_ENABLE_SWV
#undef printf
#define printf(...) ((void)0)
#endif

#endif /* APP_LOG_H */
