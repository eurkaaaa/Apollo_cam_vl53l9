/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    manual_demo_task.c
  * @brief   数据通路 demo：循环发送前/后/左/右/停 Hover 命令验证 CPX 链路
  *
  * 这是第一步「数据通路 demo」的临时验证任务，后续会替换为真正的 FlyTask
  * （避障算法 + 位置规划）。本任务只做一件事：按固定周期把一组 Hover 命令
  * 轮流发给 Crazyflie，观察它是否按预期移动，从而验证：
  *   - UART7 DMA 发送是否正常
  *   - CPX 帧编码是否正确
  *   - Crazyflie 飞控侧能否正确解析 Hover setpoint
  *
  * 命令序列（每 CMD_HOLD_MS 切一次）：
  *   前进(vx=+0.5) -> 停 -> 后退(vx=-0.5) -> 左移(vy=+0.3) -> 右移(vy=-0.3) -> 循环
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "cmsis_os2.h"
#include "crazyflie_link.h"
#include "main.h"
#include <stdio.h>

/* Private define ------------------------------------------------------------*/
#define DEMO_HOVER_HEIGHT     0.5f     /* 目标高度 0.5m（飞控 ToF 自己保持） */
#define DEMO_CMD_HOLD_MS      2000u    /* 每个命令保持时长（ms） */
#define DEMO_SEND_PERIOD_MS   200u     /* 命令重发周期（5Hz，持续喂看门狗） */

#define DEMO_NUM_STATES       5u

/* 前进速度 / 横向速度 / 后退速度 */
#define DEMO_SPEED_FWD        0.5f     /* m/s */
#define DEMO_SPEED_BACK      -0.5f     /* m/s */
#define DEMO_SPEED_SIDE       0.3f     /* m/s */

/* Private function prototypes ----------------------------------------------*/
static void demo_send_hover(float vx, float vy, float yawrate);

/**
  * @brief  数据通路 demo 任务入口。
  *
  *  上电后先等待 Crazyflie/cfclient 经 CPX 反向下发的「控制使能位」
  *  （crazyflie_control_enabled()）。未收到前不发送任何飞行命令（保持安全）。
  *  收到「开始控制」（true）后才进入前/后/左/右循环发送。
  */
void ManualDemoTask(void *argument)
{
  (void)argument;

  printf("[DEMO] ManualDemoTask start\r\n");

  /* 初始化通信层（启动 UART7 DMA 接收，用于收控制位与 CTS） */
  crazyflie_link_init();

  /* ---- 等待控制使能位：GUI(cfclient) 下发前不飞 ---- */
  printf("[DEMO] waiting for control enable from cfclient...\r\n");
  while (!crazyflie_control_enabled()) {
    osDelay(100);   /* 10Hz 轮询，低开销 */
  }
  printf("[DEMO] control enabled, arming sequence\r\n");

  /* 首包解锁：先发一次全零 Hover（对应推力锁解锁规则） */
  demo_send_hover(0.0f, 0.0f, 0.0f);
  osDelay(500);

  printf("[DEMO] link ready, start command loop\r\n");

  uint32_t state = 0u;
  uint32_t state_start = HAL_GetTick();

  for (;;) {
    /* 控制位被撤销（disarm）则停止发送，回到等待状态 */
    if (!crazyflie_control_enabled()) {
      printf("[DEMO] control disabled, stop sending\r\n");
      /* 发全零悬停命令收尾（可选：让飞控保持/悬停），然后退出循环重新等待 */
      demo_send_hover(0.0f, 0.0f, 0.0f);
      while (!crazyflie_control_enabled()) {
        osDelay(100);
      }
      printf("[DEMO] control re-enabled\r\n");
      state = 0u;
      state_start = HAL_GetTick();
    }

    uint32_t now = HAL_GetTick();

    /* 到时间切换下一个状态 */
    if ((now - state_start) >= DEMO_CMD_HOLD_MS) {
      state = (state + 1u) % DEMO_NUM_STATES;
      state_start = now;
      printf("[DEMO] switch state=%lu\r\n", (unsigned long)state);
    }

    /* 按当前状态发命令（固定周期重发，喂飞控看门狗） */
    switch (state) {
      case 0u:  demo_send_hover( DEMO_SPEED_FWD, 0.0f,              0.0f); break;  /* 前进 */
      case 1u:  demo_send_hover( 0.0f,              0.0f,            0.0f); break;  /* 停 */
      case 2u:  demo_send_hover( DEMO_SPEED_BACK,  0.0f,            0.0f); break;  /* 后退 */
      case 3u:  demo_send_hover( 0.0f,              DEMO_SPEED_SIDE, 0.0f); break;  /* 左移 */
      case 4u:  demo_send_hover( 0.0f,             -DEMO_SPEED_SIDE, 0.0f); break;  /* 右移 */
      default:  demo_send_hover( 0.0f,              0.0f,            0.0f); break;
    }

    osDelay(DEMO_SEND_PERIOD_MS);
  }
}

/**
  * @brief  发送一个 Hover 命令并打印结果。
  */
static void demo_send_hover(float vx, float vy, float yawrate)
{
  cf_link_status_t st = crazyflie_send_hover(vx, vy, yawrate, DEMO_HOVER_HEIGHT);
  if (st != CF_LINK_OK) {
    printf("[DEMO] send hover failed: %d\r\n", (int)st);
  }
}
