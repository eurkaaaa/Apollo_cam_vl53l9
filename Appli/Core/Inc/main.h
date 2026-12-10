/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined ( __ICCARM__ )
#  define CMSE_NS_CALL  __cmse_nonsecure_call
#  define CMSE_NS_ENTRY __cmse_nonsecure_entry
#else
#  define CMSE_NS_CALL  __attribute((cmse_nonsecure_call))
#  define CMSE_NS_ENTRY __attribute((cmse_nonsecure_entry))
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32n6xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* Function pointer declaration in non-secure*/
#if defined ( __ICCARM__ )
typedef void (CMSE_NS_CALL *funcptr)(void);
#else
typedef void CMSE_NS_CALL (*funcptr)(void);
#endif

/* typedef for non-secure callback functions */
typedef funcptr funcptr_NS;

/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
#define FRAME_W 804U
#define FRAME_H 704U
#define BYTES_PER_PIXEL 1U
/* Pitch must match DCMIPP hardware constraint in cmw_camera.c:958-959:
 * PixelPipePitch = (output_width * output_bpp + 31) & ~31 (32-byte aligned).
 * For 804x1 that is 832. Keep this identical to the value SetPipe() programs
 * into the DMA; any mismatch desyncs row-indexed access (diagonal tearing). */
#define FRAME_PITCH        (((FRAME_W * BYTES_PER_PIXEL) + 31U) & ~31U)
#define FRAME_BYTES (FRAME_PITCH * FRAME_H)

extern uint8_t *frame_buffer0; /* camera frame lives in HyperRAM (see main.c) */
// extern uint8_t frame_buffer1[]; /* DCMIPP capture buffer in internal SRAM (see main.c) */
/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_Pin GPIO_PIN_7
#define LED_GPIO_Port GPIOC
#define INTR_Pin GPIO_PIN_0
#define INTR_GPIO_Port GPIOD
#define INTR_EXTI_IRQn EXTI0_IRQn
#define SYNC_IN_Pin GPIO_PIN_8
#define SYNC_IN_GPIO_Port GPIOE
#define XSHUT_Pin GPIO_PIN_5
#define XSHUT_GPIO_Port GPIOD
#define SENSOR_NRST_Pin GPIO_PIN_0
#define SENSOR_NRST_GPIO_Port GPIOE
#define XSHUTDOWN_Pin GPIO_PIN_1
#define XSHUTDOWN_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */
#define CSI_SEL_Pin GPIO_PIN_13
#define CSI_SEL_GPIO_Port GPIOF

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
