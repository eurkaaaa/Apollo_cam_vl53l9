/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    crazyflie_link.h
  * @brief   Crazyflie 通信层：CPX 协议封装 + Hover setpoint 编码 + UART7 DMA
  *
  * 协议依据（Crazyflie 固件源码）：
  *   - cpx.h                : CPX 路由头位域定义
  *   - cpx_uart_transport.c : UART 链路层帧格式 + XOR CRC
  *   - crtp.h               : CRTP header 位域 + 端口枚举
  *   - crtp_generic_setpoint: Hover 包 (ID=5) 结构
  *
  * 完整帧（字节级）：
  *   [0] 0xFF           start
  *   [1] payloadLength  = 2(路由头) + 1(CRTP头) + 1(ID) + 16(hover) = 20
  *   [2] 0x4C           路由头字节0 (dest=GAP8, src=STM32, lastPacket=1)
  *   [3] 0x03           路由头字节1 (function=CRTP, version=0)
  *   [4] 0x70           CRTP header (port=7 generic setpoint, channel=0)
  *   [5] 0x05           generic setpoint ID = Hover
  *   [6..21]            hover_packet 16 字节 (4×float 小端)
  *   [22]               XOR CRC（覆盖 [0..21]，含 start，不含 CRC 自身）
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __CRAZYFLIE_LINK_H
#define __CRAZYFLIE_LINK_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/* CPX 目标/源/功能枚举（对齐 Crazyflie 固件 cpx.h） ------------------------ */
typedef enum {
    CF_CPX_T_STM32      = 1,   /* Crazyflie 上的 STM32 */
    CF_CPX_T_ESP32      = 2,   /* AI-deck 上的 ESP32 */
    CF_CPX_T_WIFI_HOST  = 3,   /* 远端 WiFi 主机 */
    CF_CPX_T_GAP8       = 4    /* AI-deck 上的 GAP8（N6 伪装成它） */
} cf_cpx_target_t;

typedef enum {
    CF_CPX_F_SYSTEM     = 1,
    CF_CPX_F_CONSOLE    = 2,
    CF_CPX_F_CRTP       = 3,
    CF_CPX_F_WIFI_CTRL  = 4,
    CF_CPX_F_APP        = 5,
    CF_CPX_F_TEST       = 0x0E,
    CF_CPX_F_BOOTLOADER = 0x0F
} cf_cpx_function_t;

/* 本机 CPX 配置：伪装 GAP8 作为目标，源用 STM32 值 ------------------------- */
#define CF_CPX_DESTINATION   CF_CPX_T_GAP8
#define CF_CPX_SOURCE        CF_CPX_T_STM32
#define CF_CPX_FUNCTION      CF_CPX_F_CRTP
#define CF_CPX_VERSION       0

/* CRTP 端口（对齐 crtp.h） -------------------------------------------------- */
#define CF_CRTP_PORT_GENERIC_SETPOINT   0x07
#define CF_CRTP_CHANNEL                 0

/* generic setpoint ID（对齐 crtp_generic_setpoint） -------------------------- */
#define CF_GENERIC_ID_HOVER             0x05

/* 帧尺寸常量 ---------------------------------------------------------------- */
#define CF_CPX_ROUTING_SIZE       2u    /* 路由头 2 字节 */
#define CF_CRTP_HEADER_SIZE       1u    /* CRTP header 1 字节 */
#define CF_HOVER_ID_SIZE          1u    /* Hover ID 1 字节 */
#define CF_HOVER_PACKET_SIZE      16u   /* 4×float */
#define CF_CPX_CRTP_PAYLOAD_SIZE  (CF_CRTP_HEADER_SIZE + CF_HOVER_ID_SIZE + CF_HOVER_PACKET_SIZE) /* 18 */
#define CF_CPX_PAYLOAD_SIZE       (CF_CPX_ROUTING_SIZE + CF_CPX_CRTP_PAYLOAD_SIZE)                /* 20 */
#define CF_FRAME_TOTAL_SIZE       (CF_CPX_PAYLOAD_SIZE + 3u)  /* start + len + payload + crc = 23 */

/* 链路状态 ------------------------------------------------------------------ */
typedef enum {
    CF_LINK_OK = 0,
    CF_LINK_ERR_BUSY,        /* 上一次 DMA 发送未完成 */
    CF_LINK_ERR_TIMEOUT,     /* 等待 CTS 超时 */
    CF_LINK_ERR_PARAM        /* 参数错误 */
} cf_link_status_t;

/* 初始化通信层（配置 UART7 DMA 接收 + 清空状态） */
void crazyflie_link_init(void);

/* 发送一个 Hover setpoint 命令
 * vx       : 机体系前进速度 (m/s)
 * vy       : 机体系横向速度 (m/s)
 * yawrate  : 偏航角速率 (deg/s)
 * z_distance: 目标高度 (m)
 * 返回 CF_LINK_OK 成功，其余为错误码 */
cf_link_status_t crazyflie_send_hover(float vx, float vy, float yawrate, float z_distance);

/* 编码一个 Hover 命令到字节缓冲（纯函数，便于测试/抓包）
 * 返回编码后的字节数（= CF_FRAME_TOTAL_SIZE） */
uint32_t crazyflie_encode_hover(uint8_t *out, uint32_t out_capacity,
                                float vx, float vy, float yawrate, float z_distance);

/* 读取飞行控制使能位（由 Crazyflie/cfclient 经 CPX 反向下发）。
 * 返回 true 表示已收到「开始控制」命令，可以发飞行命令；
 * 返回 false 表示尚未收到，应保持等待（不飞）。 */
bool crazyflie_control_enabled(void);

#ifdef __cplusplus
}
#endif

#endif /* __CRAZYFLIE_LINK_H */
