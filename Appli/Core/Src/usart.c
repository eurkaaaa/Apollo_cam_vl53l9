/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
#include "usart.h"

/* USER CODE BEGIN 0 */
#include "stm32n6xx_hal_dma.h"
/* USER CODE END 0 */

UART_HandleTypeDef huart5;
UART_HandleTypeDef huart7;

/* USER CODE BEGIN PV */
/* UART7 连接 Crazyflie：TX 用 GPDMA1 Channel0 (req 120)，RX 用 GPDMA1 Channel1 (req 119) */
DMA_HandleTypeDef hdma_uart7_tx;
DMA_HandleTypeDef hdma_uart7_rx;
/* USER CODE END PV */

/* UART5 init function */
void MX_UART5_Init(void)
{

  /* USER CODE BEGIN UART5_Init 0 */

  /* USER CODE END UART5_Init 0 */

  /* USER CODE BEGIN UART5_Init 1 */

  /* USER CODE END UART5_Init 1 */
  huart5.Instance = UART5;
  huart5.Init.BaudRate = 115200;
  huart5.Init.WordLength = UART_WORDLENGTH_8B;
  huart5.Init.StopBits = UART_STOPBITS_1;
  huart5.Init.Parity = UART_PARITY_NONE;
  huart5.Init.Mode = UART_MODE_TX_RX;
  huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart5.Init.OverSampling = UART_OVERSAMPLING_16;
  huart5.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart5.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart5.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart5, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart5, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_EnableFifoMode(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART5_Init 2 */

  /* USER CODE END UART5_Init 2 */

}
/* UART7 init function */
void MX_UART7_Init(void)
{

  /* USER CODE BEGIN UART7_Init 0 */

  /* USER CODE END UART7_Init 0 */

  /* USER CODE BEGIN UART7_Init 1 */

  /* USER CODE END UART7_Init 1 */
  huart7.Instance = UART7;
  huart7.Init.BaudRate = 576000;
  huart7.Init.WordLength = UART_WORDLENGTH_8B;
  huart7.Init.StopBits = UART_STOPBITS_1;
  huart7.Init.Parity = UART_PARITY_NONE;
  huart7.Init.Mode = UART_MODE_TX_RX;
  huart7.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart7.Init.OverSampling = UART_OVERSAMPLING_16;
  huart7.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart7.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart7.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart7) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart7, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart7, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_EnableFifoMode(&huart7) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART7_Init 2 */
  /* 启用 UART7 DMA 模式（TX=GPDMA1 Channel0 / RX=GPDMA1 Channel1）。
   * MX_UART7_DMA_Init 内部已使能 GPDMA1 时钟、通道 NVIC 以及 UART7 NVIC。 */
  MX_UART7_DMA_Init();
  /* USER CODE END UART7_Init 2 */

}

/* USER CODE BEGIN 1 */
/**
  * @brief  UART7 DMA 初始化（连接 Crazyflie）。
  *         TX: GPDMA1 Channel0 (req 120)，RX: GPDMA1 Channel1 (req 119)。
  *         配置完成后用 __HAL_LINKDMA 挂到 huart7，后续 HAL_UART_Transmit_DMA /
  *         HAL_UARTEx_ReceiveToIdle_DMA 才能使用。
  */
void MX_UART7_DMA_Init(void)
{
  /* 使能 GPDMA1 时钟 */
  __HAL_RCC_GPDMA1_CLK_ENABLE();

  /* ---- TX 通道 ---- */
  hdma_uart7_tx.Instance                     = GPDMA1_Channel0;
  hdma_uart7_tx.Init.Request                 = GPDMA1_REQUEST_UART7_TX;
  hdma_uart7_tx.Init.BlkHWRequest            = DMA_BREQ_SINGLE_BURST;
  hdma_uart7_tx.Init.Direction               = DMA_MEMORY_TO_PERIPH;
  hdma_uart7_tx.Init.SrcInc                  = DMA_SINC_INCREMENTED;   /* 内存地址自增 */
  hdma_uart7_tx.Init.DestInc                 = DMA_DINC_FIXED;         /* 外设(TDR)地址固定 */
  hdma_uart7_tx.Init.SrcDataWidth            = DMA_SRC_DATAWIDTH_BYTE;
  hdma_uart7_tx.Init.DestDataWidth           = DMA_DEST_DATAWIDTH_BYTE;
  hdma_uart7_tx.Init.Priority                = DMA_LOW_PRIORITY_LOW_WEIGHT;
  hdma_uart7_tx.Init.SrcBurstLength          = 1;
  hdma_uart7_tx.Init.DestBurstLength         = 1;
  hdma_uart7_tx.Init.TransferAllocatedPort   = DMA_SRC_ALLOCATED_PORT0 | DMA_DEST_ALLOCATED_PORT1;
  hdma_uart7_tx.Init.TransferEventMode       = DMA_TCEM_BLOCK_TRANSFER;
  hdma_uart7_tx.Init.Mode                    = DMA_NORMAL;
  if (HAL_DMA_Init(&hdma_uart7_tx) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_LINKDMA(&huart7, hdmatx, hdma_uart7_tx);
  /* 通道级安全/特权属性：工程 -mcmse（安全态），不配置 SECCFGR/PRIVCFGR 会
   * 因默认隔离属性阻断 DMA 对 SRAM/外设的访问，导致数据搬不动（IDLE 时计数器
   * 不减，回调 size=0）。通道 + 源 + 目的三者都要设 secure。 */
  if (HAL_DMA_ConfigChannelAttributes(&hdma_uart7_tx,
      DMA_CHANNEL_SEC | DMA_CHANNEL_PRIV | DMA_CHANNEL_SRC_SEC | DMA_CHANNEL_DEST_SEC) != HAL_OK)
  {
    Error_Handler();
  }

  /* ---- RX 通道 ---- */
  hdma_uart7_rx.Instance                     = GPDMA1_Channel1;
  hdma_uart7_rx.Init.Request                 = GPDMA1_REQUEST_UART7_RX;
  hdma_uart7_rx.Init.BlkHWRequest            = DMA_BREQ_SINGLE_BURST;
  hdma_uart7_rx.Init.Direction               = DMA_PERIPH_TO_MEMORY;
  hdma_uart7_rx.Init.SrcInc                  = DMA_SINC_FIXED;         /* 外设(RDR)地址固定 */
  hdma_uart7_rx.Init.DestInc                 = DMA_DINC_INCREMENTED;   /* 内存地址自增 */
  hdma_uart7_rx.Init.SrcDataWidth            = DMA_SRC_DATAWIDTH_BYTE;
  hdma_uart7_rx.Init.DestDataWidth           = DMA_DEST_DATAWIDTH_BYTE;
  hdma_uart7_rx.Init.Priority                = DMA_LOW_PRIORITY_LOW_WEIGHT;
  hdma_uart7_rx.Init.SrcBurstLength          = 1;
  hdma_uart7_rx.Init.DestBurstLength         = 1;
  hdma_uart7_rx.Init.TransferAllocatedPort   = DMA_SRC_ALLOCATED_PORT1 | DMA_DEST_ALLOCATED_PORT0;
  hdma_uart7_rx.Init.TransferEventMode       = DMA_TCEM_BLOCK_TRANSFER;
  hdma_uart7_rx.Init.Mode                    = DMA_NORMAL;
  if (HAL_DMA_Init(&hdma_uart7_rx) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_LINKDMA(&huart7, hdmarx, hdma_uart7_rx);
  /* 通道级安全/特权属性（同 TX，见上方注释） */
  if (HAL_DMA_ConfigChannelAttributes(&hdma_uart7_rx,
      DMA_CHANNEL_SEC | DMA_CHANNEL_PRIV | DMA_CHANNEL_SRC_SEC | DMA_CHANNEL_DEST_SEC) != HAL_OK)
  {
    Error_Handler();
  }

  /* NVIC 使能 GPDMA1 Channel0/1 中断（TX 完成 / RX IDLE 需要） */
  HAL_NVIC_SetPriority(GPDMA1_Channel0_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(GPDMA1_Channel0_IRQn);
  HAL_NVIC_SetPriority(GPDMA1_Channel1_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(GPDMA1_Channel1_IRQn);

  /* UART7 IDLE 中断：ReceiveToIdle_DMA 收短帧（如 FF 00）依赖它触发
   * HAL_UARTEx_RxEventCallback，缺失则 RX 回调永远不进。 */
  HAL_NVIC_SetPriority(UART7_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(UART7_IRQn);
}
/* USER CODE END 1 */

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(uartHandle->Instance==UART5)
  {
  /* USER CODE BEGIN UART5_MspInit 0 */

  /* USER CODE END UART5_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_UART5;
    PeriphClkInitStruct.Uart5ClockSelection = RCC_UART5CLKSOURCE_IC9;
    PeriphClkInitStruct.ICSelection[RCC_IC9].ClockSelection = RCC_ICCLKSOURCE_PLL2;
    PeriphClkInitStruct.ICSelection[RCC_IC9].ClockDivider = 6;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* UART5 clock enable */
    __HAL_RCC_UART5_CLK_ENABLE();

    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();
    /**UART5 GPIO Configuration
    PH2     ------> UART5_RX
    PG10     ------> UART5_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF11_UART5;
    HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF11_UART5;
    HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /* USER CODE BEGIN UART5_MspInit 1 */

  /* USER CODE END UART5_MspInit 1 */
  }
  else if(uartHandle->Instance==UART7)
  {
  /* USER CODE BEGIN UART7_MspInit 0 */

  /* USER CODE END UART7_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_UART7;
    PeriphClkInitStruct.Uart7ClockSelection = RCC_UART7CLKSOURCE_IC9;
    PeriphClkInitStruct.ICSelection[RCC_IC9].ClockSelection = RCC_ICCLKSOURCE_PLL2;
    PeriphClkInitStruct.ICSelection[RCC_IC9].ClockDivider = 6;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* UART7 clock enable */
    __HAL_RCC_UART7_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**UART7 GPIO Configuration
    PB4(NJTRST)     ------> UART7_TX
    PA3     ------> UART7_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF10_UART7;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF8_UART7;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN UART7_MspInit 1 */

  /* USER CODE END UART7_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==UART5)
  {
  /* USER CODE BEGIN UART5_MspDeInit 0 */

  /* USER CODE END UART5_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_UART5_CLK_DISABLE();

    /**UART5 GPIO Configuration
    PH2     ------> UART5_RX
    PG10     ------> UART5_TX
    */
    HAL_GPIO_DeInit(GPIOH, GPIO_PIN_2);

    HAL_GPIO_DeInit(GPIOG, GPIO_PIN_10);

  /* USER CODE BEGIN UART5_MspDeInit 1 */

  /* USER CODE END UART5_MspDeInit 1 */
  }
  else if(uartHandle->Instance==UART7)
  {
  /* USER CODE BEGIN UART7_MspDeInit 0 */

  /* USER CODE END UART7_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_UART7_CLK_DISABLE();

    /**UART7 GPIO Configuration
    PB4(NJTRST)     ------> UART7_TX
    PA3     ------> UART7_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_4);

    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_3);

  /* USER CODE BEGIN UART7_MspDeInit 1 */

  /* USER CODE END UART7_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
