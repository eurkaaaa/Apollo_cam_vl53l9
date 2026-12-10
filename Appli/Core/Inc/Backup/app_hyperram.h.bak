/**
  ******************************************************************************
  * @file    app_hyperram.h
  * @brief   HyperRAM bring-up for the AI activation window (XSPI1 @ 0x90000000).
  *
  * The device is a HyperBus HyperRAM (S27KL0643 class, 64 Mbit = 8 MB) wired on
  * XSPI1 port 1 / nCS2. Bring-up is ported from the Apollo_base reference
  * (Components/extmem + Drivers/board) and reduced to what Apollo_2 needs:
  *   controller programming -> device ID / CR0 check -> speed selection with
  *   self-test -> MPU window -> memory-mapped entry.
  *
  * Order matters: app_hyperram_init() must run before anything touches
  * 0x90000000 (i.e. before MX_X_CUBE_AI_Init()).
  ******************************************************************************
  */
#ifndef APP_HYPERRAM_H
#define APP_HYPERRAM_H

#include <stdint.h>

/* CPU view of the XSPI1 AXI window */
#define APP_HYPERRAM_BASE        0x90000000UL
#define APP_HYPERRAM_SIZE        (8UL * 1024UL * 1024UL)   /* 64 Mbit device */

/* app_hyperram_init() return codes */
#define APP_HYPERRAM_OK           0
#define APP_HYPERRAM_ERR_ROUTE   (-1)   /* XSPIM routing failed                */
#define APP_HYPERRAM_ERR_DEVICE  (-2)   /* ID/CR0/self-test failed             */
#define APP_HYPERRAM_ERR_MPU     (-3)   /* MPU window not applied              */
#define APP_HYPERRAM_ERR_MM      (-4)   /* memory-mapped entry refused         */

/*!
  * @brief  Program XSPI1 + the HyperRAM device and enter memory-mapped mode.
  * @retval APP_HYPERRAM_OK on success, negative code on failure.
  * @note   Idempotent. The XSPI1 handle must still be in RESET state, i.e.
  *         MX_XSPI1_Init() must NOT have been called.
  */
int app_hyperram_init(void);

/*!
  * @brief  Clock currently used on the HyperBus (Hz), 0 before init.
  */
uint32_t app_hyperram_clock_hz(void);

#endif /* APP_HYPERRAM_H */
