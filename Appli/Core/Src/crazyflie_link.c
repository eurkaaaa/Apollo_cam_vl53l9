/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    crazyflie_link.c
  * @brief   Crazyflie 通信层实现：CPX 编码 + Hover setpoint + UART7 DMA 收发
  *
  * 结构：
  *   - RX：UART7 DMA + IDLE 中断 → 流式解析器（FF | len | payload | XOR CRC）
  *         * 收 FF 00（len==0）：置 s_token=true、s_synced=true
  *         * 收合法数据帧：置 s_pending_ctr=true（欠 CF 一个 FF 00），
  *           并解析控制位（s_control_enabled / s_pending_ack）
  *   - TX：内部 TX 服务任务（1ms 周期）串行化所有发送，ISR 绝不直接调 HAL：
  *         1) 优先回 CTR（FF 00，不消耗令牌）：
  *            - 收到 CF 的 FF 00 后回一次（握手确认/让 CF 退出同步循环）
  *            - 收到 CF 合法数据帧后回一次（CF 侧 CTR 事件）
  *         2) 次优发控制位应答 ACK（数据帧，消耗令牌）
  *         3) 保活 CTS：无论是否同步，至少每 100ms 发一次 FF 00，避免 CF 的
  *            TX 任务（portMAX_DELAY 等 CTS）在丢一帧后永久卡死
  *         hover 由 demo 任务调用 crazyflie_send_hover() 发（同样消耗令牌）
  *
  * 令牌守恒：N6 每发一帧数据消耗 1 个 s_token；CF 收到数据帧后回 1 个 FF 00
  * 补回令牌。N6 收到 CF 数据帧后回 1 个 FF 00，让 CF 可发它队列里的下一帧。
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "crazyflie_link.h"
#include "usart.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os2.h"

#include <string.h>

/* Private define ------------------------------------------------------------*/
#define CF_SYNC_INTERVAL_MS     100u   /* FF 00 保活/同步间隔（ms）：定期给 CF 补 CTS */
#define CF_TOKEN_TIMEOUT_MS     100u   /* 等 CF 令牌(FF 00)超时（ms） */
#define CF_TX_BUSY_TIMEOUT_MS   50u    /* 等上一帧 TX DMA 完成超时（ms） */
#define CF_MAX_PAYLOAD          100u   /* CPX_UART_TRANSPORT_MTU */
#define CF_RX_BUF_SIZE          256u   /* RX DMA 缓冲（> 最大帧，32B 对齐） */
#define CF_TX_TASK_STACK_WORDS  512u   /* TX 服务任务栈（word） */
#define CF_APP_TELEMETRY_ID     0x20u  /* CF->N6 遥测 APP 消息 ID */
#define CF_APP_TELEMETRY_DATA_LEN 38u  /* id1 + flags1 + 9*float36 */
#define CF_APP_TELEMETRY_FRAME_LEN (CF_CPX_ROUTING_SIZE + CF_APP_TELEMETRY_DATA_LEN) /* 40 */

/* Private typedef -----------------------------------------------------------*/
typedef enum {
    CF_RX_WAIT_START = 0,   /* 找 0xFF */
    CF_RX_WAIT_LEN,         /* 读 payloadLength */
    CF_RX_WAIT_PAYLOAD,     /* 读 payload（route + data） */
    CF_RX_WAIT_CRC          /* 读 XOR CRC */
} cf_rx_state_t;

/* Private variables ---------------------------------------------------------*/
/* 发送/令牌状态（任务与 ISR 共享，标志位读写均为单字节原子操作；
 * 复合的"检查+修改"统一用 taskENTER_CRITICAL 保护） */
static volatile bool   s_tx_busy = false;          /* TX DMA 进行中 */
static volatile bool   s_token = false;            /* 持有 CF 给的发送令牌 */
static volatile bool   s_synced = false;           /* 已收到过 CF 的 FF 00 */
static volatile bool   s_control_enabled = false;  /* 控制使能位（arm/disarm） */
static volatile bool   s_pending_ctr = false;      /* 欠 CF 一个 FF 00 回令 */
static volatile int8_t s_pending_ack = -1;         /* -1 无；0/1 待回 ACK 值 */

/* CF 回传位姿（RX 中断写入，任务经 crazyflie_get_pose 临界区读取） */
static volatile float    s_pose_x = 0.0f, s_pose_y = 0.0f, s_pose_z = 0.0f;
static volatile float    s_pose_vx = 0.0f, s_pose_vy = 0.0f, s_pose_vz = 0.0f;
static volatile float    s_pose_roll = 0.0f, s_pose_pitch = 0.0f, s_pose_yaw = 0.0f;
static volatile uint8_t  s_pose_flags = 0u;
static volatile bool     s_pose_valid = false;
static volatile uint32_t s_pose_ts_ms = 0u;
static volatile uint32_t s_pose_count = 0u;

/* 发送缓冲：32 字节对齐（D-Cache 行），DMA 读前 Clean */
static uint8_t s_tx_frame[32]  __attribute__((aligned(32)));   /* Hover 帧（23B） */
static uint8_t s_ctr_frame[32] __attribute__((aligned(32))) = {0xFFu, 0x00u}; /* FF 00 */
static uint8_t s_ack_frame[32] __attribute__((aligned(32)));   /* 控制位应答（6B） */

/* RX DMA 缓冲（32 字节对齐） */
static uint8_t s_rx_buf[CF_RX_BUF_SIZE] __attribute__((aligned(32)));

/* RX 流式解析器状态（仅 UART7 中断上下文访问） */
static cf_rx_state_t s_rx_state = CF_RX_WAIT_START;
static uint8_t s_rx_len = 0u;
static uint8_t s_rx_idx = 0u;
static uint8_t s_rx_crc = 0u;
static uint8_t s_rx_payload[CF_MAX_PAYLOAD];

/* 调试观测（不打印，调试器变量窗口查看） */
static volatile uint32_t s_rx_evt_count    = 0u;  /* RX 回调次数 */
static volatile uint32_t s_rx_frame_count  = 0u;  /* 收到的合法数据帧数 */
static volatile uint32_t s_rx_crc_err_count = 0u; /* CRC 失败丢帧数 */
static volatile uint32_t s_rx_err_count    = 0u;  /* UART 错误回调次数 */
static volatile uint32_t s_rx_last_size    = 0u;  /* 最近一次 IDLE 回调 size */
static volatile uint8_t  s_rx_snap[8]      = {0}; /* 最近一次收到的前 8 字节 */
static volatile uint32_t s_rx_last_error   = 0u;  /* 最近一次 HAL ErrorCode */
static volatile uint32_t s_token_timeout_count = 0u; /* 等令牌超时次数 */
static volatile uint32_t s_tx_ctr_count    = 0u;  /* 已发 FF 00 次数 */
static volatile uint32_t s_tx_ack_count    = 0u;  /* 已发 ACK 次数 */
static volatile uint32_t s_tx_hover_count  = 0u;  /* 已发 Hover 次数 */

/* TX 服务任务 */
static osThreadId_t s_tx_task_id = NULL;
static const osThreadAttr_t s_tx_task_attr = {
    .name       = "CpxTxTask",
    .priority   = (osPriority_t)osPriorityNormal,
    .stack_size = CF_TX_TASK_STACK_WORDS * 4u,
};

/* Private prototypes --------------------------------------------------------*/
static void cf_rx_arm(void);
static void cf_rx_byte(uint8_t b);
static void cf_on_token(void);
static void cf_on_frame(uint8_t len, const uint8_t *payload);
static void cf_cache_clean(const uint8_t *buf, uint32_t len);
static bool cf_tx_dma_start(const uint8_t *buf, uint16_t len);
static bool cf_tx_claim_busy(void);
static bool cf_take_token(void);
static void cf_give_token(void);
static void cf_build_ack(uint8_t val);
static void cf_tx_service_task(void *argument);

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  初始化通信层。
  *         启动 UART7 DMA+IDLE 接收，并创建 TX 服务任务（同步握手/CTR 回令/
  *         控制位 ACK 全由该任务后台处理）。非阻塞。
  */
void crazyflie_link_init(void)
{
    s_tx_busy = false;
    s_token = false;
    s_synced = false;
    s_control_enabled = false;
    s_pending_ctr = false;
    s_pending_ack = -1;

    s_rx_state = CF_RX_WAIT_START;
    s_rx_len = 0u;
    s_rx_idx = 0u;
    s_rx_crc = 0u;

    cf_rx_arm();

    if (s_tx_task_id == NULL) {
        s_tx_task_id = osThreadNew(cf_tx_service_task, NULL, &s_tx_task_attr);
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
  * @brief  是否已完成与 CF 的 FF 00 握手。
  */
bool crazyflie_link_synced(void)
{
    return s_synced;
}

/**
  * @brief  读取 CF 回传的位姿快照（临界区防止与 RX 中断撕裂）。
  * @retval true 收到过遥测；out->fresh 表示最近 500ms 内有新帧。
  */
bool crazyflie_get_pose(crazyflie_pose_t *out)
{
    if (out == NULL) {
        return false;
    }

    taskENTER_CRITICAL();
    out->x        = s_pose_x;
    out->y        = s_pose_y;
    out->z        = s_pose_z;
    out->vx       = s_pose_vx;
    out->vy       = s_pose_vy;
    out->vz       = s_pose_vz;
    out->roll     = s_pose_roll;
    out->pitch    = s_pose_pitch;
    out->yaw      = s_pose_yaw;
    out->armed    = (uint8_t)((s_pose_flags & 0x01u) ? 1u : 0u);
    out->can_fly  = (uint8_t)((s_pose_flags & 0x02u) ? 1u : 0u);
    out->flying   = (uint8_t)((s_pose_flags & 0x04u) ? 1u : 0u);
    out->valid    = s_pose_valid;
    out->timestamp_ms = s_pose_ts_ms;
    out->count    = s_pose_count;
    out->rx_frames = s_rx_frame_count;
    out->crc_errors = s_rx_crc_err_count;
    taskEXIT_CRITICAL();

    out->fresh = out->valid && ((HAL_GetTick() - out->timestamp_ms) < 500u);
    return out->valid;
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
  * @brief  发送一个 Hover setpoint 命令（任务上下文调用）。
  *
  *   令牌协议：先等 CF 发来的 FF 00（s_token），消耗令牌后再发一帧；
  *   CF 收到这帧后会回 FF 00 把令牌补回来，下一帧才有令牌可用。
  *   超时兜底：100ms 没等到令牌也照样发一帧（CF 收到后仍会回 FF 00 重建令牌）。
  */
cf_link_status_t crazyflie_send_hover(float vx, float vy, float yawrate, float z_distance)
{
    uint32_t len = crazyflie_encode_hover(s_tx_frame, sizeof(s_tx_frame),
                                          vx, vy, yawrate, z_distance);
    if (len == 0u) {
        return CF_LINK_ERR_PARAM;
    }

    /* 1) 等 CF 令牌（FF 00） */
    bool got_token = false;
    uint32_t t0 = HAL_GetTick();
    while ((HAL_GetTick() - t0) < CF_TOKEN_TIMEOUT_MS) {
        if (cf_take_token()) {
            got_token = true;
            break;
        }
        osDelay(1);
    }
    if (!got_token) {
        s_token_timeout_count++;
    }

    /* 2) 等上一帧 TX DMA 完成并占用发送权 */
    uint32_t t1 = HAL_GetTick();
    while (!cf_tx_claim_busy()) {
        if ((HAL_GetTick() - t1) >= CF_TX_BUSY_TIMEOUT_MS) {
            if (got_token) {
                cf_give_token();   /* 没发出去，令牌还回去 */
            }
            return CF_LINK_ERR_BUSY;
        }
        osDelay(1);
    }

    /* 3) 启动 DMA 发送（DMA TC 回调里清 s_tx_busy） */
    if (!cf_tx_dma_start(s_tx_frame, (uint16_t)len)) {
        if (got_token) {
            cf_give_token();
        }
        return CF_LINK_ERR_BUSY;
    }

    s_tx_hover_count++;
    return CF_LINK_OK;
}

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Clean D-Cache（长度向上取整到 32 字节行）。
  */
static void cf_cache_clean(const uint8_t *buf, uint32_t len)
{
    uint32_t bytes = (len + 31u) & ~31u;
    SCB_CleanDCache_by_Addr((uint32_t *)buf, (int32_t)bytes);
}

/**
  * @brief  启动 UART7 TX DMA。调用前必须已持有 s_tx_busy。
  *         失败时释放 s_tx_busy 并返回 false（HAL 没把 DMA 发起来）。
  */
static bool cf_tx_dma_start(const uint8_t *buf, uint16_t len)
{
    cf_cache_clean(buf, (uint32_t)len);
    if (HAL_UART_Transmit_DMA(&huart7, (uint8_t *)buf, len) != HAL_OK) {
        taskENTER_CRITICAL();
        s_tx_busy = false;
        taskEXIT_CRITICAL();
        return false;
    }
    return true;
}

/**
  * @brief  原子地占用发送权（s_tx_busy: 0 -> 1）。
  */
static bool cf_tx_claim_busy(void)
{
    bool ok = false;
    taskENTER_CRITICAL();
    if (!s_tx_busy) {
        s_tx_busy = true;
        ok = true;
    }
    taskEXIT_CRITICAL();
    return ok;
}

/**
  * @brief  原子地消耗一个令牌。
  */
static bool cf_take_token(void)
{
    bool ok = false;
    taskENTER_CRITICAL();
    if (s_token) {
        s_token = false;
        ok = true;
    }
    taskEXIT_CRITICAL();
    return ok;
}

/**
  * @brief  归还一个令牌（发送失败时恢复）。
  */
static void cf_give_token(void)
{
    taskENTER_CRITICAL();
    s_token = true;
    taskEXIT_CRITICAL();
}

/**
  * @brief  构造控制位应答帧：FF 03 61 05 <ack> <crc>
  *         route: dest=STM32(1) | src=GAP8(4)<<3 | last=1<<6 = 0x61
  *         byte1: func=APP(5) | ver=0 = 0x05
  */
static void cf_build_ack(uint8_t val)
{
    s_ack_frame[0] = 0xFFu;
    s_ack_frame[1] = 0x03u;
    s_ack_frame[2] = 0x61u;
    s_ack_frame[3] = 0x05u;
    s_ack_frame[4] = val;
    uint8_t crc = 0u;
    for (uint32_t i = 0u; i < 5u; i++) {
        crc ^= s_ack_frame[i];
    }
    s_ack_frame[5] = crc;
}

/**
  * @brief  TX 服务任务：唯一串行化发送者（除 hover 外）。
  *         1) 回 CTR（FF 00）；2) 发控制位 ACK；3) 未同步时周期发 FF 00。
  */
static void cf_tx_service_task(void *argument)
{
    (void)argument;
    uint32_t last_sync = 0u;
    bool have_last = false;

    for (;;) {
        uint32_t now = HAL_GetTick();
        bool sent = false;

        /* 1) 欠 CF 的 CTR 回令（FF 00）：最高优先级，不消耗令牌 */
        bool do_ctr = false;
        taskENTER_CRITICAL();
        if (!s_tx_busy && s_pending_ctr) {
            s_pending_ctr = false;
            s_tx_busy = true;
            do_ctr = true;
        }
        taskEXIT_CRITICAL();
        if (do_ctr) {
            if (cf_tx_dma_start(s_ctr_frame, 2u)) {
                s_tx_ctr_count++;
                last_sync = now;
                have_last = true;
            } else {
                taskENTER_CRITICAL();
                s_pending_ctr = true;   /* 没发起来，下一轮重试 */
                taskEXIT_CRITICAL();
            }
            sent = true;
        }

        /* 2) 控制位应答 ACK（数据帧，需消耗一个令牌） */
        if (!sent) {
            int8_t ack = -1;
            bool do_ack = false;
            taskENTER_CRITICAL();
            if (!s_tx_busy && s_pending_ack >= 0 && s_token) {
                s_token = false;
                ack = s_pending_ack;
                s_pending_ack = -1;
                s_tx_busy = true;
                do_ack = true;
            }
            taskEXIT_CRITICAL();
            if (do_ack) {
                cf_build_ack((uint8_t)ack);
                if (cf_tx_dma_start(s_ack_frame, 6u)) {
                    s_tx_ack_count++;
                } else {
                    taskENTER_CRITICAL();
                    s_token = true;
                    if (s_pending_ack < 0) {
                        s_pending_ack = ack;
                    }
                    taskEXIT_CRITICAL();
                }
                sent = true;
            }
        }

        /* 3) 保活 CTS：无论是否已同步，至少每 100ms 发一次 FF 00。
         *    CF 的 TX 任务在发送一帧后以 portMAX_DELAY 等 N6 的 FF 00（CTS）；
         *    若某帧丢失/被丢，没有这个保活 CF 会永久卡在等 CTS（遥测/控制位都发
         *    不出来）。补一个 FF 00 即可让 CF 继续发下一帧（即使某些帧被丢）。 */
        if (!sent) {
            if (!have_last || (now - last_sync) >= CF_SYNC_INTERVAL_MS) {
                if (cf_tx_claim_busy()) {
                    if (cf_tx_dma_start(s_ctr_frame, 2u)) {
                        s_tx_ctr_count++;
                        last_sync = now;
                        have_last = true;
                    }
                }
            }
        }

        osDelay(1);
    }
}

/**
  * @brief  启动一轮 UART7 DMA + IDLE 接收（仅在 RxState == READY 时生效）。
  *         挂 DMA 前 Clean+Invalidate 整段缓冲，避免脏缓存行回写盖掉 DMA 数据。
  */
static void cf_rx_arm(void)
{
    if ((huart7.hdmarx == NULL) || (huart7.RxState != HAL_UART_STATE_READY)) {
        return;
    }
    SCB_CleanInvalidateDCache_by_Addr((uint32_t *)s_rx_buf, (int32_t)CF_RX_BUF_SIZE);
    (void)HAL_UARTEx_ReceiveToIdle_DMA(&huart7, s_rx_buf, CF_RX_BUF_SIZE);
}

/**
  * @brief  收到 CF 的 FF 00（令牌帧）：获得发送权 + 标记已同步，
  *         并回一个 FF 00（s_pending_ctr）。
  *
  *   回 FF 00 的作用：
  *     1) CF 启动同步循环（cpx_uart_transport.c:191-196）死等对方的 FF 00
  *        （ESP_CTS_EVENT）才退出；若 CF 的 RX 任务起来晚了、漏掉了 N6 同步
  *        阶段发的 FF 00，这里收到 CF 的 FF 00 后再回一个就能把 CF 拉出循环，
  *        也顺带解决 CF 中途复位后重新握手的问题；
  *     2) 相当于给 CF 补充发送权（CF 的 CTS 位是 latched 单 bit，多给无害）。
  *   CF 收到 FF 00 只置 CTS 位、不会回 FF 00，所以不会形成 ping-pong 死循环。
  */
static void cf_on_token(void)
{
    s_token = true;
    s_synced = true;
    s_pending_ctr = true;
}

/**
  * @brief  收到 CF 一帧 CRC 校验通过的数据：按令牌协议欠对方一个 FF 00，
  *         并解析控制位包（route: dest=GAP8, src=STM32, func=APP, data[0]=0/1）。
  */
static void cf_on_frame(uint8_t len, const uint8_t *payload)
{
    s_rx_frame_count++;
    s_synced = true;
    s_pending_ctr = true;   /* 收到合法数据 → 回 FF 00（CF 侧 CTR 事件） */

    if (len < 3u) {
        return;             /* 只有路由头没有数据，不处理 */
    }

    uint8_t route0 = payload[0];
    uint8_t route1 = payload[1];
    uint8_t dest   = (uint8_t)(route0 & 0x07u);
    uint8_t func   = (uint8_t)(route1 & 0x3Fu);
    uint8_t ver    = (uint8_t)((route1 >> 6) & 0x03u);

    if ((dest == (uint8_t)CF_CPX_T_GAP8) &&
        (func == (uint8_t)CF_CPX_F_APP) &&
        (ver  == (uint8_t)CF_CPX_VERSION)) {
        /* 遥测帧：payload[2]=0x20, payload[3]=flags, payload[4..] = 9×float */
        if (payload[2] == CF_APP_TELEMETRY_ID) {
            if (len >= CF_APP_TELEMETRY_FRAME_LEN) {
                float f[9];
                uint8_t flags = payload[3];
                memcpy(f, &payload[4], sizeof(f));
                s_pose_x     = f[0];
                s_pose_y     = f[1];
                s_pose_z     = f[2];
                s_pose_vx    = f[3];
                s_pose_vy    = f[4];
                s_pose_vz    = f[5];
                s_pose_roll  = f[6];
                s_pose_pitch = f[7];
                s_pose_yaw   = f[8];
                s_pose_flags = flags;
                s_pose_ts_ms = HAL_GetTick();
                s_pose_valid = true;
                s_pose_count++;
            }
            return;             /* 控制位分支不受影响 */
        }

        uint8_t val = payload[2];
        if (val == 0x01u || val == 0x00u) {
            s_control_enabled = (val == 0x01u);
            s_pending_ack = (int8_t)val;
        }
    }
}

/**
  * @brief  RX 流式解析器（逐字节喂入，跨多次 IDLE 回调保持状态）。
  *         帧格式：FF | len | payload[len] | XOR CRC；len==0 即令牌 FF 00。
  *         CRC 失败只丢帧并重新找 FF，不置任何错误状态。
  */
static void cf_rx_byte(uint8_t b)
{
    switch (s_rx_state) {
    case CF_RX_WAIT_START:
        if (b == 0xFFu) {
            s_rx_crc = 0xFFu;       /* CRC 覆盖 start 字节 */
            s_rx_state = CF_RX_WAIT_LEN;
        }
        break;

    case CF_RX_WAIT_LEN:
        s_rx_crc ^= b;
        if (b == 0u) {
            s_rx_state = CF_RX_WAIT_START;
            cf_on_token();
        } else if (b > CF_MAX_PAYLOAD) {
            s_rx_state = CF_RX_WAIT_START;   /* 非法长度，重同步 */
        } else {
            s_rx_len = b;
            s_rx_idx = 0u;
            s_rx_state = CF_RX_WAIT_PAYLOAD;
        }
        break;

    case CF_RX_WAIT_PAYLOAD:
        s_rx_payload[s_rx_idx++] = b;
        s_rx_crc ^= b;
        if (s_rx_idx >= s_rx_len) {
            s_rx_state = CF_RX_WAIT_CRC;
        }
        break;

    case CF_RX_WAIT_CRC:
        s_rx_state = CF_RX_WAIT_START;
        if (b == s_rx_crc) {
            cf_on_frame(s_rx_len, s_rx_payload);
        } else {
            s_rx_crc_err_count++;
        }
        break;

    default:
        s_rx_state = CF_RX_WAIT_START;
        break;
    }
}

/* USER CODE BEGIN 0 */

/* UART7 收发回调（DMA 模式） -------------------------------------------------------- */

/**
  * @brief  TX DMA 发送完成回调：清除忙碌标志。
  */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == UART7) {
        s_tx_busy = false;
    }
}

/**
  * @brief  RX 事件回调（IDLE/DMA 完成）：取数据喂流式解析器，先重挂接收。
  *
  *   中断上下文只做：读缓冲 → 逐字节解析置标志 → 重挂 DMA。
  *   所有 UART 发送都在任务里做（TX 服务任务 / crazyflie_send_hover），
  *   中断里绝不调 HAL_UART_Transmit_DMA。
  */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
    if (huart->Instance != UART7) {
        return;
    }

    s_rx_evt_count++;
    s_rx_last_size = size;

    if (size > 0u) {
        uint32_t n = (size <= CF_RX_BUF_SIZE) ? (uint32_t)size : CF_RX_BUF_SIZE;

        /* DMA 写入不经过 D-Cache：读前失效整段缓冲，逐字节喂解析器 */
        SCB_InvalidateDCache_by_Addr((uint32_t *)s_rx_buf, (int32_t)CF_RX_BUF_SIZE);
        for (uint32_t i = 0u; i < n; i++) {
            if (i < sizeof(s_rx_snap)) {
                s_rx_snap[i] = s_rx_buf[i];
            }
            cf_rx_byte(s_rx_buf[i]);
        }
    }

    /* 先重挂再退出回调：HAL 在回调返回前已把 RX DMA 停掉，拖得越久越容易丢字节 */
    cf_rx_arm();
}

/**
  * @brief  UART 错误回调（ORE/FE/NE 等溢出/帧错误）。
  *         读 RDR 冲掉残留字节、复位解析器重同步，并重新挂接收。
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance != UART7) {
        return;
    }

    s_rx_err_count++;
    s_rx_last_error = huart->ErrorCode;

    (void)huart->Instance->RDR;

    s_rx_state = CF_RX_WAIT_START;   /* 丢字节后帧可能已错位，重同步 */
    cf_rx_arm();
}

/* USER CODE END 0 */
