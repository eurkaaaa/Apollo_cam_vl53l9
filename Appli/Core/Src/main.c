/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os2.h"
#include "cacheaxi.h"
#include "csi.h"
#include "dcmipp.h"
#include "i2c.h"
#include "spi.h"
#include "usart.h"
#include "xspi.h"
#include "xspim.h"
#include "gpio.h"
#include "app_x-cube-ai.h"
#include "app_freertos.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* Not present in this project (left over from the reference example) - none of
 * these is actually used below, so they are disabled to keep the build clean.
 * Re-enable them if you add the corresponding drivers back. */
/* #include "semperflash_drv.h" */
/* #include "mt25ql512abb.h"  */
/* #include "mcu_cache.h"     */
/* #include "npu_cache.h"     */
#include "app_config.h"
#include "vd55g1.h"
#include "isp_core.h"
#include "cmw_camera.h"
#include "network_config.h"
#include "app_hyperram.h"
#include <stdio.h>
#include "app_log.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DEBUGPRINT_RATE 8000000
#define SWO_CODR_ADDR 0xE0040010
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
ISP_HandleTypeDef  hcamera_isp;

uint8_t csi_control = 0;
static __IO uint32_t NbMainFrames = 0;

/* Camera frame buffer in HyperRAM. The NPU activation pool1 now extends to
 * 0x90436F20 (4.2 MB, see network_generate_report.txt "Used memory ranges"),
 * and npuRAM3..6 occupy internal AXISRAM 0x34200000..0x343C0000, so the frame
 * must sit BEHIND pool1: 0x90500000 is 32-byte aligned (DCMIPP requirement)
 * and leaves ~660 KB headroom before the end of the 8 MB HyperRAM.
 * The window is configured Normal non-cacheable by app_hyperram_init()
 * (MPU region 7), so no cache maintenance is required around the DMA. */
uint8_t *frame_buffer0 = (uint8_t *)0x90500000UL;
// __attribute__((section(".dcmipp_framebuffer")))
// __attribute__((aligned(32)))
// uint8_t frame_buffer1[FRAME_BYTES];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void MX_FREERTOS_Init(void);
static void SystemIsolation_Config(void);
/* USER CODE BEGIN PFP */
void RISAF_Config(void);
void system_init_post(void);
static void set_risaf_default(RISAF_TypeDef *risaf);
static uint32_t get_risaf_max_addr(RISAF_TypeDef *risaf);
static void cam_log_frame_stats(const uint8_t *fb, uint32_t frames);
static void cam_log_rows(const uint8_t *fb);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();

  /* USER CODE BEGIN Init */
  /* NPU clocks + NPU cache init (must run after RISAF/RIF configuration) */
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DBGMCU->CR |= 0x00300000;
  ITM->TCR = ITM_TCR_ITMENA_Msk;
  ITM->TER = 0x1UL;
  /* USER CODE END Init */

  /* USER CODE BEGIN SysInit */
  system_init_post();   /* align with Apollo_1: AXI SRAM clocks, SRAMSD clear, cache active */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_CACHEAXI_Init();
  MX_DCMIPP_Init();
  MX_I2C1_Init();
  MX_I2C2_Init();
  MX_I2C4_Init();
  MX_SPI5_Init();
  MX_UART5_Init();
  MX_UART7_Init();
//  MX_XSPI1_Init();
//  MX_XSPI2_Init();

  if ( app_hyperram_init() != APP_HYPERRAM_OK) {
    Error_Handler();
  }

  SystemIsolation_Config();
  /* USER CODE BEGIN 2 */

  MX_X_CUBE_AI_Init();
  RISAF_Config();
  /*** Post Processing ********************************************************
   * The ST wrapper (app_postprocess*_od_st_ssd_uf.c) depends on ll_aton
   * (ll_aton_rt_user_api.h / NN_Instance_TypeDef), which is only available
   * when the model is compiled with ST Edge AI/ATON. For an X-CUBE-AI
   * generated network the post-processing is done by ssd_post_process.c
   * (called from post_process() in app_x-cube-ai.c), so nothing to do here.
   ***************************************************************************/
  HAL_GPIO_WritePin(CSI_SEL_GPIO_Port, CSI_SEL_Pin, RESET);
  HAL_Delay(200);
  CMW_CameraInit_t camera_init = {
    .width = FRAME_W,
    .height = FRAME_H,
    .fps = 10,
    .pixel_format = 1,
    .mirror_flip = 0
  };

  HAL_GPIO_WritePin(XSHUTDOWN_GPIO_Port, XSHUTDOWN_Pin, RESET);
  HAL_Delay(200);
  HAL_GPIO_WritePin(XSHUTDOWN_GPIO_Port, XSHUTDOWN_Pin, SET);
  HAL_Delay(200);
  
  uint8_t ret = 0;
  ret = CMW_CAMERA_Init(&camera_init);
  if(ret != CMW_ERROR_NONE){
	printf("[Camera]:Init Failed\r\n");
    HAL_Delay(100);
  }

  /* 采集启动已移入 CameraTask（app_freertos.c），不再在裸机阶段启动。
   * 推理也已移入 InferenceTask，故此处不再调用 MX_X_CUBE_AI_Process()。 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();
  /* Call init function for freertos objects (in app_freertos.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief RIF Initialization Function
  * @param None
  * @retval None
  */
  static void SystemIsolation_Config(void)
{

/* USER CODE BEGIN RIF_Init 0 */

/* USER CODE END RIF_Init 0 */

  /* set all required IPs as secure privileged */
  __HAL_RCC_RIFSC_CLK_ENABLE();
  __HAL_RCC_RAMCFG_CLK_ENABLE();   /* required before RAMCFG_SRAMx_AXI->CR (SRAMSD) writes in system_init_post() */

  /*RIMC configuration*/
  RIMC_MasterConfig_t RIMC_master = {0};
  RIMC_master.MasterCID = RIF_CID_1;
  RIMC_master.SecPriv = RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_NPRIV;
  HAL_RIF_RIMC_ConfigMasterAttributes(RIF_MASTER_INDEX_DCMIPP, &RIMC_master);
  HAL_RIF_RIMC_ConfigMasterAttributes(RIF_MASTER_INDEX_NPU, &RIMC_master);

  /* RIF-Aware IPs Config */
	/*RISUP configuration*/
	HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_I2C1 , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
	HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_I2C2 , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
	HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_UART5 , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
	HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_UART7 , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
	HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_CSI , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
	HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_DCMIPP , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_NPU , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_TIM1, RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);
  /* GPDMA1（UART7 的 DMA）也需要配置 RIF 安全属性，否则 CPU/DMA 访问受限 */
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_AWARE_PERIPH_INDEX_GPDMA1, RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);

  /* set up PWR configuration */
  HAL_PWR_ConfigAttributes(PWR_ITEM_WKUP1,PWR_SEC_NPRIV);

  /* set up GPIO configuration */
  HAL_GPIO_ConfigPinAttributes(GPIOA,GPIO_PIN_1,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOA,GPIO_PIN_3,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOB,GPIO_PIN_4,GPIO_PIN_SEC|GPIO_PIN_NPRIV);  /* UART7_TX */
  HAL_GPIO_ConfigPinAttributes(GPIOB,GPIO_PIN_10,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOB,GPIO_PIN_11,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOC,GPIO_PIN_1,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOC,GPIO_PIN_7,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOD,GPIO_PIN_0,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOD,GPIO_PIN_5,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_0,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_5,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_8,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_13,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_14,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOF,GPIO_PIN_11,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOF,GPIO_PIN_12,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOF,GPIO_PIN_15,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOG,GPIO_PIN_10,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOH,GPIO_PIN_2,GPIO_PIN_SEC|GPIO_PIN_NPRIV);

/* USER CODE BEGIN RIF_Init 1 */

/* USER CODE END RIF_Init 1 */
/* USER CODE BEGIN RIF_Init 2 */
  HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSI, RCC_MCODIV_5);
  HAL_RCC_MCOConfig(RCC_MCO2, RCC_MCO2SOURCE_HSI, RCC_MCODIV_5);

  __HAL_RCC_AXISRAM1_MEM_CLK_ENABLE();
  __HAL_RCC_AXISRAM2_MEM_CLK_ENABLE();
  __HAL_RCC_AXISRAM3_MEM_CLK_ENABLE();
  __HAL_RCC_AXISRAM4_MEM_CLK_ENABLE();
  __HAL_RCC_AXISRAM5_MEM_CLK_ENABLE();
  __HAL_RCC_AXISRAM6_MEM_CLK_ENABLE();
/* USER CODE END RIF_Init 2 */

}

/* USER CODE BEGIN 4 */

/* Frame diagnostics modelled on Apollo_base Components/camera/Src/camera.c.
 * Sample a 16x16 grid over the real DMA layout (row stride = FRAME_PITCH,
 * NOT FRAME_W) so min/max/avg/checksum reflect what the sensor actually
 * wrote. A flat min==max means no image; a checksum that changes frame to
 * frame means live data; diagonal streaks in an exported dump with a stable
 * checksum usually mean a pitch/crop mismatch. */
static void cam_log_frame_stats(const uint8_t *fb, uint32_t frames)
{
  uint32_t n = 0UL, sum = 0UL;
  uint32_t mn = 255UL, mx = 0UL;
  uint32_t chk = 2166136261UL;          /* FNV-1a seed */

  for (uint32_t y = 0U; y < FRAME_H; y += 16U) {
    const uint8_t *row = &fb[y * FRAME_PITCH];
    for (uint32_t x = 0U; x < FRAME_W; x += 16U) {
      uint32_t v = row[x];
      if (v < mn) mn = v;
      if (v > mx) mx = v;
      sum += v;
      chk ^= v;
      chk *= 16777619UL;
      n++;
    }
  }
  printf("[CAM] frames=%lu %ux%u pitch=%u min=%u max=%u avg=%u chk=%08lX n=%lu\r\n",
         (unsigned long)frames, (unsigned)FRAME_W, (unsigned)FRAME_H,
         (unsigned)FRAME_PITCH, (unsigned)mn, (unsigned)mx,
         (unsigned)(sum / n), (unsigned long)chk, (unsigned long)n);
}

/* Dump a few complete rows (with padding) so pitch can be verified: the
 * first FRAME_W bytes are active pixels, the remaining (FRAME_PITCH-FRAME_W)
 * bytes are DCMIPP padding. If active pixels repeat with period FRAME_W
 * instead of FRAME_PITCH, the crop stride is wrong. */
static void cam_log_rows(const uint8_t *fb)
{
  const uint32_t rows[3] = {0U, FRAME_H / 2U, FRAME_H - 1U};
  for (uint32_t r = 0U; r < 3U; r++) {
    const uint8_t *row = &fb[rows[r] * FRAME_PITCH];
    printf("[CAM] row%lu y=%lu first16=", (unsigned long)r, (unsigned long)rows[r]);
    for (uint32_t k = 0U; k < 16U; k++) printf("%02X ", row[k]);
    printf(" pad=");
    for (uint32_t k = FRAME_W; k < FRAME_W + 8U; k++) printf("%02X ", row[k]);
    printf("\r\n");
  }
}

static uint32_t get_risaf_max_addr(RISAF_TypeDef *risaf)
{
  uint32_t max_addr = 0U;
  if      ((risaf == RISAF1_S)  || (risaf == RISAF1_NS))  {max_addr = RISAF1_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF2_S)  || (risaf == RISAF2_NS))  {max_addr = RISAF2_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF3_S)  || (risaf == RISAF3_NS))  {max_addr = RISAF3_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF4_S)  || (risaf == RISAF4_NS))  {max_addr = RISAF4_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF5_S)  || (risaf == RISAF5_NS))  {max_addr = RISAF5_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF6_S)  || (risaf == RISAF6_NS))  {max_addr = RISAF6_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF7_S)  || (risaf == RISAF7_NS))  {max_addr = RISAF7_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF8_S)  || (risaf == RISAF8_NS))  {max_addr = RISAF8_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF9_S)  || (risaf == RISAF9_NS))  {max_addr = RISAF9_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF11_S) || (risaf == RISAF11_NS)) {max_addr = RISAF11_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF12_S) || (risaf == RISAF12_NS)) {max_addr = RISAF12_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF13_S) || (risaf == RISAF13_NS)) {max_addr = RISAF13_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF14_S) || (risaf == RISAF14_NS)) {max_addr = RISAF14_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF15_S) || (risaf == RISAF15_NS)) {max_addr = RISAF15_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF21_S) || (risaf == RISAF21_NS)) {max_addr = RISAF21_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF22_S) || (risaf == RISAF22_NS)) {max_addr = RISAF22_LIMIT_ADDRESS_SPACE_SIZE;}
  else if ((risaf == RISAF23_S) || (risaf == RISAF23_NS)) {max_addr = RISAF23_LIMIT_ADDRESS_SPACE_SIZE;}
  return max_addr;
}

static void set_risaf_default(RISAF_TypeDef *risaf)
{
  RISAF_BaseRegionConfig_t risaf_conf;  
  risaf_conf.StartAddress = 0x0;
  risaf_conf.EndAddress   = get_risaf_max_addr(risaf); /* as the default config */
  risaf_conf.Filtering    = RISAF_FILTER_ENABLE; // Base region enable (otherwise access control is secure, privileged, trusted domain CID = 1)
  risaf_conf.PrivWhitelist  = RIF_CID_NONE; /* PRIVC=0 denies ALL privileged accesses: the CPU runs privileged (CID1) and the debug DAP is privileged too - with RIF_CID_NONE the first data access after Filtering=ENABLE hard-faults (observed at set_risaf_default(RISAF3_S), the SRAM2 holding .bss/.data) */
  risaf_conf.ReadWhitelist  = RIF_CID_MASK; // apps running in all compartments can R in this region
  risaf_conf.WriteWhitelist = RIF_CID_MASK; // apps running in all compartments can W in this region
  // Configure 2 regions with this config, fully overlapping, one for secure one for non secure accesses:
  risaf_conf.Secure = RIF_ATTRIBUTE_SEC;    // Only secure requests can access this region
  HAL_RIF_RISAF_ConfigBaseRegion(risaf, 0, &risaf_conf);
  risaf_conf.Secure = RIF_ATTRIBUTE_NSEC;    // Only non-secure requests can access this region
  HAL_RIF_RISAF_ConfigBaseRegion(risaf, 1, &risaf_conf);
}

void RISAF_Config(void)
{
  /*
  *  Note: before to set a risaf for a given IP, the IP
  *        should be clocked.
  */
  set_risaf_default(RISAF1_S);
  set_risaf_default(RISAF2_S);          /* SRAM1_AXI */
  set_risaf_default(RISAF3_S);          /* SRAM2_AXI */
  set_risaf_default(RISAF4_S);
  set_risaf_default(RISAF5_S);
  set_risaf_default(RISAF6_S);          /* SRAM3,4,5,6_AXI */
  set_risaf_default(RISAF11_S);         /* XSPI1 */
  set_risaf_default(RISAF12_S);         /* XSPI2 */
}

void system_init_post(void)
{  
  __HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_RCC_CRC_CLK_ENABLE();
   
  /* Enable NPU RAMs (4x448KB) + CACHEAXI */
  RCC->MEMENR |= RCC_MEMENR_AXISRAM3EN | RCC_MEMENR_AXISRAM4EN | RCC_MEMENR_AXISRAM5EN | RCC_MEMENR_AXISRAM6EN;
  RCC->MEMENR |= RCC_MEMENR_CACHEAXIRAMEN; // RCC_MEMENR_NPUCACHERAMEN;
  RAMCFG_SRAM2_AXI->CR &= ~RAMCFG_CR_SRAMSD;
  RAMCFG_SRAM3_AXI->CR &= ~RAMCFG_CR_SRAMSD;
  RAMCFG_SRAM4_AXI->CR &= ~RAMCFG_CR_SRAMSD;
  RAMCFG_SRAM5_AXI->CR &= ~RAMCFG_CR_SRAMSD;
  RAMCFG_SRAM6_AXI->CR &= ~RAMCFG_CR_SRAMSD;
    
  /* Allow caches to be activated. Default value is 1, but the current boot sets it to 0 */
  MEMSYSCTL->MSCR |= MEMSYSCTL_MSCR_DCACTIVE_Msk | MEMSYSCTL_MSCR_ICACTIVE_Msk;
}


/* ----------------------------------------------------------------------------
 * printf 输出互斥保护
 * ----------------------------------------------------------------------------
 * printf -> _write -> __io_putchar -> ITM_SendChar（SWV/ITM 调试口）。
 * 输出被三个上下文并发使用：VSYNC 中断（[CAP]）、ProcessTask（[IN]/[INFER]/
 * [RECYCLE]）、CameraTask（[Camera]）。ITM 单字节写是共享资源，无锁时多线程
 * 会把不同日志的字节交错。
 *
 * 这里用「关中断临界区」做保护，而不是 FreeRTOS 互斥锁，原因：
 *   1) osMutexAcquire 不能在中断上下文调用（VSYNC 中断里有 printf），会死锁；
 *   2) __disable_irq/__enable_irq 在任务和中断上下文都安全；
 *   3) ITM_SendChar 单字节轮询极快，关中断窗口极短（微秒级），
 *      不会影响 333ms 的帧中断时序。
 *
 * 注意：__disable_irq 会关掉所有可屏蔽中断，包含 NPU/DCMIPP 完成中断，
 * 但 printf 本身不涉及 WFE 等待，且窗口极短，可接受。
 * -------------------------------------------------------------------------- */
int __io_putchar(int ch)
{
  ITM_SendChar(ch);
  return ch;
}

int _write(int file, char *ptr, int len)
{
	(void)file;
	int DataIdx;
	uint32_t primask = __get_PRIMASK();

	__disable_irq();                    /* 进入临界区，独占 ITM */
	for (DataIdx = 0; DataIdx < len; DataIdx++)
	{
		__io_putchar(*ptr++);
	}
	__set_PRIMASK(primask);             /* 恢复原中断使能状态（中断安全） */
	return len;
}

void HAL_DCMIPP_PIPE_FrameEventCallback(DCMIPP_HandleTypeDef *hdcmipp, uint32_t Pipe)
{
  if (Pipe == DCMIPP_PIPE1) {
    NbMainFrames++;
    NotifyFrameDone();
  }
}

void HAL_DCMIPP_PIPE_VsyncEventCallback(DCMIPP_HandleTypeDef *hdcmipp, uint32_t Pipe)
{
  if (Pipe == DCMIPP_PIPE1) {
    NotifyVsync(hdcmipp);
  }
}
/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
