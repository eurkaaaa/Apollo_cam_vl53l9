/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    crazyflie_link.h
  * @brief   Crazyflie 通信层：CPX 协议封装 + Hover setpoint 编码 + UART7 DMA
  *
  * 协议依据（Crazyflie 固件源码）：
  *   - cpx.h                : CPX 路由头位域定义
  *   - cpx_uart_transport.c : UART 链路层帧格式 + XOR CRC + CTS/CTR 令牌流控
  *   - crtp.h               : CRTP header 位域 + 端口枚举
  *   - crtp_generic_setpoint: Hover 包 (ID=5) 结构
  *
  * 完整帧（字节级）：
  *   [0] 0xFF           start
  *   [1] payloadLength  = 2(路由头) + 1(CRTP头) + 1(ID) + 16(hover) = 20
  *   [2] 0x61           路由头字节0 (dest=STM32(1), src=GAP8(4), lastPacket=1)
  *   [3] 0x03           路由头字节1 (function=CRTP(3), version=0)
  *   [4] 0x70           CRTP header (port=7 generic setpoint, channel=0)
  *   [5] 0x05           generic setpoint ID = Hover
  *   [6..21]            hover_packet 16 字节 (4×float 小端)
  *   [22]               XOR CRC（覆盖 [0..21]，含 start，不含 CRC 自身）
  *
  * 令牌流控（对齐 CF cpx_uart_transport.c 的 RX/TX 两个任务，N6 做镜像）：
  *   - "FF 00"（payloadLength==0）是令牌帧，无 payload、无 CRC。
  *   - CF -> N6 的 FF 00：授予 N6 发送一帧数据的权利（N6 内部 s_token）。
 *   - N6 -> CF 的 FF 00：
 *       a) 启动同步阶段：未收到过 CF 的 FF 00 前每 100ms 发一次；
 *       b) 收到 CF 的 FF 00 后回一次（确认握手 / 让 CF 退出同步循环）；
 *       c) 收到 CF 一帧合法数据后回一次（CF 侧 CTR 事件驱动）；
 *       d) 保活：无论状态如何，至少每 100ms 发一次（CF 的 TX 任务发送后以
 *          portMAX_DELAY 等 CTS，若丢失一帧又没有保活会永久卡死）。
  *   - N6 每发一帧数据（hover / 控制位应答 ACK）消耗一个令牌；
  *     CF 收到后会回一个 FF 00 把令牌补回来。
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

/* 本机 CPX 配置：N6 伪装成 GAP8（源），hover 命令发往飞控 STM32（目标） -----
 * 方向依据（CF 侧 cpx_external_router.c 的 route()）：
 *   - dest=GAP8/ESP32/WIFI_HOST → 转发回 UART2（又发回给 N6，死循环）
 *   - dest=STM32               → cpxInternalRouterRouteIn（进飞控 commander）
 * 所以发 hover 给飞控，dest 必须是 STM32(1)，源用 GAP8(4)（N6 顶替 AI-deck）。 */
#define CF_CPX_DESTINATION   CF_CPX_T_STM32
#define CF_CPX_SOURCE        CF_CPX_T_GAP8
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
    CF_LINK_ERR_TIMEOUT,     /* 等待对端令牌超时（内部已兜底发送） */
    CF_LINK_ERR_PARAM        /* 参数错误 */
} cf_link_status_t;

/* CF 回传的估计位姿（来自 CF 的 stateEstimate 日志组，20Hz）------------------
 * 线上格式：CPX_F_APP / dest=GAP8 / src=STM32
 *   data[0]     0x20 (遥测 ID)
 *   data[1]     flags: bit0 armed, bit1 canFly, bit2 flying
 *   data[2..37] 9 × float 小端：x,y,z [m], vx,vy,vz [m/s], roll,pitch,yaw [deg]
 *   （控制位包是 1 字节 data[0]=0/1，长度不同，不会混淆）
 * 世界系坐标：x 前、y 左、z 上，位置由 Flow deck + ToF 估计。 */
typedef struct {
    float x, y, z;           /* 位置 m */
    float vx, vy, vz;        /* 速度 m/s */
    float roll, pitch, yaw;  /* 姿态 deg */
    uint8_t armed;           /* 飞控已解锁 */
    uint8_t can_fly;         /* 飞控满足飞行条件 */
    uint8_t flying;          /* 正在飞 */
    bool valid;              /* 至少收到过一帧合法遥测 */
    bool fresh;              /* 距最近一次遥测 < 500ms（数据新鲜） */
    uint32_t timestamp_ms;   /* 最近一帧接收时刻 HAL_GetTick */
    uint32_t count;          /* 累计收到的遥测帧数 */
    uint32_t rx_frames;      /* 诊断：累计校验通过的 CPX 数据帧数 */
    uint32_t crc_errors;     /* 诊断：累计 CRC 失败丢帧数 */
} crazyflie_pose_t;

/* 初始化通信层：启动 UART7 DMA 接收 + 内部 TX 服务任务（同步/回令/ACK 全自动）。
 * 非阻塞；首次与 CF 的 FF 00 握手由内部任务在后台完成。 */
void crazyflie_link_init(void);

/* 读取 CF 回传的位姿快照（任务上下文调用，内部临界区拷贝）。
 * 返回 true 表示收到过遥测；out->fresh 需为 true 才可信。 */
bool crazyflie_get_pose(crazyflie_pose_t *out);

/* 发送一个 Hover setpoint 命令（任务上下文调用，不可在中断里调）。
 * 流程：等 CF 令牌(FF 00，超时 100ms 兜底) → 消耗令牌 → DMA 发送一帧。
 * 返回 CF_LINK_OK 表示已交给 DMA，其余为错误码。 */
cf_link_status_t crazyflie_send_hover(float vx, float vy, float yawrate, float z_distance);

/* 编码一个 Hover 命令到字节缓冲（纯函数，便于测试/抓包）
 * 返回编码后的字节数（= CF_FRAME_TOTAL_SIZE） */
uint32_t crazyflie_encode_hover(uint8_t *out, uint32_t out_capacity,
                                float vx, float vy, float yawrate, float z_distance);

/* 读取飞行控制使能位（由 Crazyflie/cfclient 经 CPX 反向下发）。
 * 返回 true 表示已收到「开始控制」命令，可以发飞行命令；
 * 返回 false 表示尚未收到，应保持等待（不飞）。 */
bool crazyflie_control_enabled(void);

/* 是否已完成与 CF 的 FF 00 握手（调试/打印用）。 */
bool crazyflie_link_synced(void);

#ifdef __cplusplus
}
#endif

#endif /* __CRAZYFLIE_LINK_H */
