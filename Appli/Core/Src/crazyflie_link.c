/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    crazyflie_link.c
  * @brief   Crazyflie 通信层实现：CPX 编码 + Hover setpoint + UART7 DMA 收发
  *
  * 协议要点（详见 crazyflie_link.h 头注释）：
  *   - CPX 路由头 2 字节：dest(3b)|src(3b)|last(1b)|rsvd(1b) + func(6b)|ver(2b)
  *   - CRTP header 1 字节：port(4b 高)|channel(2b 低)
  *   - XOR CRC：从 start 字节到 payload 末尾逐字节异或，不含 CRC 自身
  *   - 流控：每发一包等待 Crazyflie 回 0xFF 0x00 (CTS)
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "crazyflie_link.h"
#include "usart.h"
#include "main.h"

#include <string.h>

/* Private define ------------------------------------------------------------*/
/* CTS（clear-to-send）等待超时，毫秒 */
#define CF_CTS_TIMEOUT_MS      100u
/* 命令发送最小间隔（保护飞控，避免灌爆 commander） */
#define CF_MIN_SEND_INTERVAL_MS 20u

/* Private variables ---------------------------------------------------------*/
static volatile bool  s_tx_busy = false;      /* TX DMA 是否忙碌 */
static volatile bool  s_cts_ok  = false;      /* 是否收到 CTS (0xFF 0x00) */
static volatile uint32_t s_last_send_tick = 0u;

/* 飞行控制使能位：由 Crazyflie 经 CPX APP 包反向下发。
 * 上电默认 false（不飞），收到 0x01 才置 true（开始控制）。 */
static volatile bool s_control_enabled = false;

/* RX DMA 环形缓冲（CPX 帧最长 103 字节，给足余量） */
#define CF_RX_BUF_SIZE  256u
static uint8_t s_rx_buf[CF_RX_BUF_SIZE];

/* Private prototypes --------------------------------------------------------*/
static void cf_link_set_tx_busy(bool busy);
static cf_link_status_t cf_wait_cts(uint32_t timeout_ms);

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  初始化通信层。
  *         启动 UART7 的 DMA 接收（IDLE 中断判断帧结束）。
  */
void crazyflie_link_init(void)
{
    s_tx_busy = false;
    s_cts_ok  = false;
    s_last_send_tick = 0u;
    s_control_enabled = false;

    /* 启动 DMA + IDLE 接收，用于收取 Crazyflie 的 CTS/位姿回传 */
    /* 注意：若 UART7 未配置 DMA（huart7.hdmarx == NULL），此调用会失败，
     * 这里做防御，失败不影响发送（demo 阶段发送优先）。 */
    if (huart7.hdmarx != NULL) {
        HAL_UARTEx_ReceiveToIdle_DMA(&huart7, s_rx_buf, CF_RX_BUF_SIZE);
    }
}

/**
  * @brief  读取飞行控制使能位。
  * @retval true 已收到「开始控制」，可发飞行命令；false 尚未收到，应保持等待。
  */
bool crazyflie_control_enabled(void)
{
    return s_control_enabled;
}

/**
  * @brief  编码一个 Hover 命令到字节缓冲（纯函数，无副作用）。
  * @retval 返回编码字节数，或 0 表示容量不足
  */
uint32_t crazyflie_encode_hover(uint8_t *out, uint32_t out_capacity,
                                float vx, float vy, float yawrate, float z_distance)
{
    if (out == NULL || out_capacity < CF_FRAME_TOTAL_SIZE) {
        return 0u;
    }

    /* 1. 构造路由头（2 字节） */
    uint8_t route_byte0 = (uint8_t)(CF_CPX_DESTINATION & 0x07)          /* dest 低3位 */
                        | (uint8_t)((CF_CPX_SOURCE & 0x07) << 3)         /* src  中3位 */
                        | (uint8_t)(1u << 6);                            /* lastPacket=1 */
    uint8_t route_byte1 = (uint8_t)(CF_CPX_FUNCTION & 0x3F)             /* func 低6位 */
                        | (uint8_t)((CF_CPX_VERSION & 0x03) << 6);       /* ver  高2位 */

    /* 2. 构造 CRTP header：port(高4位) | channel(低2位) */
    uint8_t crtp_hdr = (uint8_t)((CF_CRTP_PORT_GENERIC_SETPOINT & 0x0F) << 4)
                     | (uint8_t)(CF_CRTP_CHANNEL & 0x03);

    /* 3. Hover 包 4 个 float（小端） */
    uint8_t hover[CF_HOVER_PACKET_SIZE];
    float vals[4] = { vx, vy, yawrate, z_distance };
    memcpy(hover, vals, sizeof(vals));   /* ARM 平台 float 即小端 IEEE754 */

    /* 4. 组装 payload = 路由头 + CRTP header + Hover ID + Hover 包 */
    uint32_t idx = 0u;
    out[idx++] = 0xFF;                    /* start */
    out[idx++] = (uint8_t)CF_CPX_PAYLOAD_SIZE;  /* payloadLength = 20 */
    out[idx++] = route_byte0;
    out[idx++] = route_byte1;
    out[idx++] = crtp_hdr;
    out[idx++] = CF_GENERIC_ID_HOVER;
    memcpy(&out[idx], hover, CF_HOVER_PACKET_SIZE);
    idx += CF_HOVER_PACKET_SIZE;

    /* 5. XOR CRC：覆盖 [0 .. idx-1]，即含 start，不含 CRC 自身 */
    uint8_t crc = 0u;
    for (uint32_t i = 0u; i < idx; i++) {
        crc ^= out[i];
    }
    out[idx++] = crc;

    return idx;   /* 应为 CF_FRAME_TOTAL_SIZE = 23 */
}

/**
  * @brief  发送一个 Hover setpoint 命令。
  *         阻塞式：编码 -> 等上一包发完 -> DMA 发送 -> 等 CTS。
  */
cf_link_status_t crazyflie_send_hover(float vx, float vy, float yawrate, float z_distance)
{
    uint8_t frame[CF_FRAME_TOTAL_SIZE];
    uint32_t len = crazyflie_encode_hover(frame, sizeof(frame), vx, vy, yawrate, z_distance);
    if (len == 0u) {
        return CF_LINK_ERR_PARAM;
    }

    /* 发送节流：避免灌爆飞控 */
    uint32_t now = HAL_GetTick();
    if ((now - s_last_send_tick) < CF_MIN_SEND_INTERVAL_MS) {
        /* 间隔过短，阻塞等待（demo 简单处理） */
        HAL_Delay(CF_MIN_SEND_INTERVAL_MS - (now - s_last_send_tick));
    }

    /* 等上一包发完 */
    uint32_t spin = 0u;
    while (s_tx_busy && spin < CF_CTS_TIMEOUT_MS) {
        HAL_Delay(1);
        spin++;
    }
    if (s_tx_busy) {
        return CF_LINK_ERR_BUSY;
    }

    /* 标记忙碌 + 清 CTS，启动 DMA 发送 */
    cf_link_set_tx_busy(true);
    s_cts_ok = false;

    if (HAL_UART_Transmit_DMA(&huart7, frame, len) != HAL_OK) {
        cf_link_set_tx_busy(false);
        return CF_LINK_ERR_PARAM;
    }

    s_last_send_tick = HAL_GetTick();

    /* 等待 CTS（demo 阻塞式；后续可改为事件驱动） */
    cf_link_status_t st = cf_wait_cts(CF_CTS_TIMEOUT_MS);
    if (st != CF_LINK_OK) {
        return st;
    }

    return CF_LINK_OK;
}

/* Private functions ---------------------------------------------------------*/

static void cf_link_set_tx_busy(bool busy)
{
    s_tx_busy = busy;
}

/**
  * @brief  阻塞等待 Crazyflie 回 CTS（0xFF 0x00）。
  *         超时返回 CF_LINK_ERR_TIMEOUT。
  */
static cf_link_status_t cf_wait_cts(uint32_t timeout_ms)
{
    uint32_t t0 = HAL_GetTick();
    while ((HAL_GetTick() - t0) < timeout_ms) {
        if (s_cts_ok) {
            return CF_LINK_OK;
        }
        HAL_Delay(1);
    }
    return CF_LINK_ERR_TIMEOUT;
}

/* USER CODE BEGIN 0 */

/* UART7 DMA 相关回调 -------------------------------------------------------- */

/**
  * @brief  TX DMA 发送完成回调：清除忙碌标志。
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == UART7) {
        cf_link_set_tx_busy(false);
    }
}

/**
  * @brief  RX 事件回调（IDLE 中断）：一帧数据收完，解析 CTS 或控制位。
  *
  *  Crazyflie 经 CPX over UART2 反向下发的帧格式（对齐 cpx_uart_transport.c）：
  *    [0] 0xFF             start
  *    [1] payloadLength    = 2(route) + dataLen
  *    [2] route 字节0      dest:3 | src:3 | lastPacket:1 | reserved:1
  *    [3] route 字节1      function:6 | version:2
  *    [4..] data
  *    [尾] XOR CRC
  *
  *  控制位包：dest=GAP8(4) src=STM32(1) function=APP(5)，data=[0x01/0x00]。
  *  对应 route[2]=0x4C（dest=4,src=1,last=1），route[3]=0x05（func=5,ver=0）。
  */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
    if (huart->Instance != UART7) {
        return;
    }

    /* 识别 CTS：收到 [0xFF, 0x00] 表示 Crazyflie clear-to-send */
    if (size >= 2u && s_rx_buf[0] == 0xFFu && s_rx_buf[1] == 0x00u) {
        s_cts_ok = true;
    }
    /* 识别控制位包：0xFF + payloadLength(=3) + route[0x4C] + route[0x05] + data */
    else if (size >= 5u && s_rx_buf[0] == 0xFFu && s_rx_buf[1] == 0x03u &&
             s_rx_buf[2] == 0x4Cu && s_rx_buf[3] == 0x05u) {
        /* data[0] = 控制位（0x01=开始，0x00=停止） */
        if (s_rx_buf[4] == 0x01u) {
            s_control_enabled = true;
        } else if (s_rx_buf[4] == 0x00u) {
            s_control_enabled = false;
        }
    }

    /* 重新启动 DMA + IDLE 接收 */
    if (huart->hdmarx != NULL) {
        HAL_UARTEx_ReceiveToIdle_DMA(huart, s_rx_buf, CF_RX_BUF_SIZE);
    }
}

/* USER CODE END 0 */
