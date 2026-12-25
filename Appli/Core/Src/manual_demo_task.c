/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    manual_demo_task.c
  * @brief   CPX 链路任务 + N6 外环闭环位置控制 + 方向验证序列 + 安全降落
  *
  * 外环结构（同前）：
  *   1) CF 以 20Hz 回传 stateEstimate 位姿（x,y,z,vx,vy,vz,roll,pitch,yaw
  *      + armed/canFly/flying），见 crazyflie_get_pose()；
  *   2) N6 对目标 (x, y, z, yaw) 做 P/PD 外环，算出机体系速度；
  *   3) 经 CPX-UART 以 Hover (ID=5) 每 100ms 下发给 CF（持续喂看门狗）。
  *
  * 坐标系（对齐 CF position_controller_pid.c）：
  *   - stateEstimate：世界系，x 前、y 左、z 上（上电时朝向为 x 轴），
  *     yaw 逆时针为正（deg）；
  *   - hover vx/vy：机体系（velocity_body），x 前、y 左；
  *   - hover yawrate：CF 的 legacyHoverDecoder 取了负号
  *     （attitudeRate.yaw = -yawrate），所以下发时乘 s_yaw_sign（默认 -1）。
  *
  * 自动验证序列（控制使能 + Arm/canFly 后自动运行一次，约 15~20s）：
  *   settle       悬停 (0,0,0.5m, yaw=0) 1s
  *   1 FWD  +x    ( 0.30, 0.00)
  *   2 LEFT +y    ( 0.30, 0.30)
  *   3 BACK -x    ( 0.00, 0.30)
  *   4 RIGHT -y   ( 0.00, 0.00)   ← 绕正方形回原点
  *   5 YAW +90°                    ← 带方向自适应（符号反了自动翻转）
  *   6 YAW  0°
  *   7 LAND       z 0.50 -> 0 @ 0.20 m/s 斜坡，触地后停发
  *   每步到位（位置容差 5cm / 偏航 6°）立即进入下一步，超时则打印并继续。
  *
  * 安全策略：
  *   - 未收到控制使能（cfclient 下发）→ 不发任何飞行命令；
  *   - 遥测超时（>300ms）/ 未解锁(armed=0) / 不可飞(canFly=0)
  *     → 速度与偏航速度清零（原地悬停 / 等解锁）；
  *   - 安全越界：|x|或|y| > 0.70m 或 z > 1.20m
  *     → 目标锁定为当前位姿，零速度悬停，中止序列；
  *   - 控制使能被撤销 → 5 帧零速度制动，中止序列。
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "cmsis_os2.h"
#include "crazyflie_link.h"
#include "main.h"
#include "usart.h"       /* huart7：轮询调试用 */
#include <math.h>
#include <stdio.h>

/* Private define ------------------------------------------------------------*/
/* ---- 周期与超时 ---- */
#define DEMO_SEND_PERIOD_MS    100u     /* 下发周期 10Hz（CF 看门狗 2s，遥测 20Hz） */
#define DEMO_TELEM_TIMEOUT_MS  300u     /* 遥测超时阈值（ms） */

/* ---- 外环参数 ---- */
#define DEMO_POS_KP            1.0f     /* 位置 -> 速度 比例 [1/s] */
#define DEMO_POS_KD            0.30f    /* 速度阻尼（抑制超调） */
#define DEMO_VEL_MAX_MPS       0.25f    /* 水平速度限幅 [m/s] */
#define DEMO_POS_DEADBAND_M    0.02f    /* 位置到位死区 [m] */
#define DEMO_YAW_KP            1.5f     /* 偏航角 -> 偏航角速度 比例 [1/s] */
#define DEMO_YAW_RATE_MAX_DPS  45.0f    /* 偏航角速度限幅 [deg/s] */
#define DEMO_YAW_DEADBAND_DEG  2.0f     /* 偏航到位死区 [deg] */

/* ---- 验证序列参数 ---- */
#define SEQ_HOLD_ALT_M         0.50f    /* 悬停高度（绝对高度，CF 用 ToF 保持） */
#define SEQ_STEP_M             0.30f    /* 每个方向平移距离 [m] */
#define SEQ_POS_TOL_M          0.05f    /* 到位判定：位置容差 [m] */
#define SEQ_YAW_TOL_DEG        6.0f     /* 到位判定：偏航容差 [deg] */
#define SEQ_MOVE_TIMEOUT_MS    3000u    /* 单段平移最长耗时 */
#define SEQ_YAW_STEP_DEG       90.0f    /* 验证旋转角度（逆时针为正） */
#define SEQ_YAW_TIMEOUT_MS     4000u    /* 旋转段最长耗时 */
#define SEQ_SETTLE_MS          1000u    /* 开始前稳定等待 */
#define SEQ_LAND_RATE_MPS      0.20f    /* 降落斜坡下降速率 [m/s] */
#define SEQ_LAND_TIMEOUT_MS    8000u    /* 触地等待超时 */
#define SEQ_SAFE_XY_M          0.70f    /* 安全边界：水平越界 [m] */
#define SEQ_SAFE_Z_MAX_M       1.20f    /* 安全边界：高度越界 [m] */

#define DEMO_RAD_PER_DEG       0.017453292519943295f

/* Private variables ---------------------------------------------------------*/
/* 当前闭环控制目标（世界系） */
static float s_tgt_x = 0.0f;
static float s_tgt_y = 0.0f;
static float s_tgt_z = SEQ_HOLD_ALT_M;
static float s_tgt_yaw = 0.0f;

/* 偏航下发符号：hover yawrate = s_yaw_sign * yaw_rate_ccw。
 * CF legacyHoverDecoder 对 yawrate 取负，故默认 -1；验证时若检测到方向相反
 * 会自动翻转本符号。 */
static float s_yaw_sign = -1.0f;

/* 最近一次控制步的状态快照（供序列状态机判定到位/越界） */
static crazyflie_pose_t s_pose;
static bool s_telem_ok = false;
static bool s_active = false;
static bool s_safety_abort = false;

/* Private function prototypes ----------------------------------------------*/
static void  demo_control_step(void);
static void  demo_send_hover(float vx, float vy, float yawrate);
static float demo_clampf(float v, float lo, float hi);
static float demo_wrap180(float deg);

static bool  seq_verify_run(void);
static void  seq_wait_hold(const char *name, uint32_t ms);
static bool  seq_step_move(const char *name, float tx, float ty, float tyaw, uint32_t timeout_ms);
static bool  seq_step_yaw(const char *name, float tyaw, uint32_t timeout_ms);
static bool  seq_land(void);
static bool  seq_control_lost(void);

/**
  * @brief  任务入口：等控制使能 -> 等待 Arm/遥测 -> 自动验证序列 -> 停止。
  */
void ManualDemoTask(void *argument)
{
  (void)argument;

  printf("[DEMO] ManualDemoTask start\r\n");

  /* 初始化通信层：启动 UART7 DMA 接收 + TX 服务任务。
   * FF 00 同步握手、CTR 回令、控制位 ACK 都由通信层内部任务自动处理。 */
  crazyflie_link_init();

  /* ---- 等待控制使能位：GUI(cfclient) 下发前不飞 ---- */
  printf("[DEMO] waiting for control enable from cfclient...\r\n");
  bool synced_printed = false;
  while (!crazyflie_control_enabled()) {
    if (!synced_printed && crazyflie_link_synced()) {
      printf("[DEMO] CPX-UART synced with CF (FF 00 handshake done)\r\n");
      synced_printed = true;
    }
    osDelay(20);
  }
  printf("[DEMO] control enabled\r\n");

  /* ---- 自动方向验证序列（含降落），只跑一次 ---- */
  bool ok = seq_verify_run();
  if (ok) {
    printf("[SEQ] verification sequence COMPLETE\r\n");
  } else {
    printf("[SEQ] verification sequence ABORTED\r\n");
  }

  /* 序列结束后不再下发 hover（已落地 / 或已中止悬停等待人工处理） */
  for (;;) {
    osDelay(1000);
  }
}

/**
  * @brief  自动验证序列：稳定 -> 前/左/后/右 -> 旋转 -> 旋转回 -> 降落。
  * @return true 全部完成；false 被安全/使能撤销中止。
  */
static bool seq_verify_run(void)
{
  uint32_t t_start = HAL_GetTick();
  const float d = SEQ_STEP_M;

  printf("[SEQ] waiting for ARM & telemetry (cfclient Arm / canFly)...\r\n");
  for (;;) {
    if (seq_control_lost()) {
      return false;
    }
    demo_control_step();
    if (s_safety_abort) {
      return false;
    }
    if (s_active && s_telem_ok) {
      break;
    }
    osDelay(DEMO_SEND_PERIOD_MS);
  }

  printf("[SEQ] start: alt=%dcm step=%dcm yaw=%ddeg\r\n",
         (int)(SEQ_HOLD_ALT_M * 100.0f), (int)(d * 100.0f), (int)SEQ_YAW_STEP_DEG);

  /* 0) 稳定悬停 */
  seq_wait_hold("SETTLE", SEQ_SETTLE_MS);
  if (s_safety_abort) {
    return false;
  }

  /* 1~4) 绕正方形：前 -> 左 -> 后 -> 右，单轴 30cm，最后回原点 */
  if (!seq_step_move("FWD +x",  d,     0.0f, 0.0f, SEQ_MOVE_TIMEOUT_MS)) { return false; }
  if (!seq_step_move("LEFT +y", d,     d,    0.0f, SEQ_MOVE_TIMEOUT_MS)) { return false; }
  if (!seq_step_move("BACK -x", 0.0f,  d,    0.0f, SEQ_MOVE_TIMEOUT_MS)) { return false; }
  if (!seq_step_move("RIGHT -y", 0.0f, 0.0f, 0.0f, SEQ_MOVE_TIMEOUT_MS)) { return false; }

  /* 5~6) 旋转 +90° 再回 0°（自动检测旋转方向符号） */
  if (!seq_step_yaw("YAW +90", SEQ_YAW_STEP_DEG, SEQ_YAW_TIMEOUT_MS)) { return false; }
  if (!seq_step_yaw("YAW 0",   0.0f,             SEQ_YAW_TIMEOUT_MS)) { return false; }

  /* 7) 斜坡降落 */
  if (!seq_land()) {
    return false;
  }

  printf("[SEQ] done in %u ms\r\n", (unsigned)(HAL_GetTick() - t_start));
  return true;
}

/**
  * @brief  保持当前目标悬停等待 ms 毫秒（每 100ms 一步闭环）。
  */
static void seq_wait_hold(const char *name, uint32_t ms)
{
  uint32_t t0 = HAL_GetTick();
  printf("[SEQ] %s (%u ms)\r\n", name, (unsigned)ms);
  while ((HAL_GetTick() - t0) < ms) {
    if (seq_control_lost()) {
      return;
    }
    demo_control_step();
    if (s_safety_abort) {
      return;
    }
    osDelay(DEMO_SEND_PERIOD_MS);
  }
}

/**
  * @brief  平移一步：设置目标 (tx,ty,SEQ_HOLD_ALT,tyaw)，到位或超时返回。
  * @return false 表示被中止（越界/使能撤销）。
  */
static bool seq_step_move(const char *name, float tx, float ty, float tyaw, uint32_t timeout_ms)
{
  uint32_t t0 = HAL_GetTick();

  s_tgt_x = tx;
  s_tgt_y = ty;
  s_tgt_z = SEQ_HOLD_ALT_M;
  s_tgt_yaw = tyaw;

  printf("[SEQ] %s target x=%dcm y=%dcm\r\n",
         name, (int)(tx * 100.0f), (int)(ty * 100.0f));

  for (;;) {
    if (seq_control_lost()) {
      return false;
    }
    demo_control_step();
    if (s_safety_abort) {
      return false;
    }

    if (s_telem_ok && s_active) {
      float ex = fabsf(tx - s_pose.x);
      float ey = fabsf(ty - s_pose.y);
      float eyaw = fabsf(demo_wrap180(tyaw - s_pose.yaw));
      if ((ex < SEQ_POS_TOL_M) && (ey < SEQ_POS_TOL_M) && (eyaw < SEQ_YAW_TOL_DEG)) {
        printf("[SEQ] %s reached %ums (x=%d y=%d cm)\r\n",
               name, (unsigned)(HAL_GetTick() - t0),
               (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f));
        return true;
      }
    }

    if ((HAL_GetTick() - t0) >= timeout_ms) {
      printf("[SEQ] %s TIMEOUT %ums (x=%d y=%d cm), continue\r\n",
             name, (unsigned)timeout_ms,
             (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f));
      return true;
    }

    osDelay(DEMO_SEND_PERIOD_MS);
  }
}

/**
  * @brief  旋转一步（位置保持原点）：目标 yaw=tyaw，到位或超时返回。
  *         前 500ms 内检测误差是否在减小；若误差反而增大说明旋转方向符号
  *         相反，自动翻转 s_yaw_sign 并打印。
  * @return false 表示被中止。
  */
static bool seq_step_yaw(const char *name, float tyaw, uint32_t timeout_ms)
{
  uint32_t t0 = HAL_GetTick();
  bool have_ref = false;
  bool sign_checked = false;
  float err0 = 0.0f;

  s_tgt_x = 0.0f;
  s_tgt_y = 0.0f;
  s_tgt_z = SEQ_HOLD_ALT_M;
  s_tgt_yaw = tyaw;

  printf("[SEQ] %s target yaw=%ddeg\r\n", name, (int)tyaw);

  for (;;) {
    if (seq_control_lost()) {
      return false;
    }
    demo_control_step();
    if (s_safety_abort) {
      return false;
    }

    if (s_telem_ok && s_active) {
      float err = demo_wrap180(tyaw - s_pose.yaw);
      float aerr = fabsf(err);

      if (!have_ref) {
        have_ref = true;
        err0 = aerr;
      }

      /* 500ms 后做一次方向判断（误差反向增大 -> 符号反了） */
      if (!sign_checked && ((HAL_GetTick() - t0) >= 500u)) {
        sign_checked = true;
        if (aerr > err0 + 3.0f) {
          s_yaw_sign = -s_yaw_sign;
          printf("[SEQ] yaw direction inverted -> flip sign to %d\r\n", (int)s_yaw_sign);
        }
      }

      if (aerr < SEQ_YAW_TOL_DEG) {
        printf("[SEQ] %s reached %ums (yaw=%d deg)\r\n",
               name, (unsigned)(HAL_GetTick() - t0), (int)s_pose.yaw);
        return true;
      }
    }

    if ((HAL_GetTick() - t0) >= timeout_ms) {
      printf("[SEQ] %s TIMEOUT %ums (yaw=%d deg), continue\r\n",
             name, (unsigned)timeout_ms, (int)s_pose.yaw);
      return true;
    }

    osDelay(DEMO_SEND_PERIOD_MS);
  }
}

/**
  * @brief  斜坡降落：目标高度 0.50 -> 0 @ 0.20 m/s，接近地面后保持 z=0，
  *         直到 CF 报 flying=0 或 z<3cm 或超时，然后停止下发。
  * @return false 表示被中止。
  */
static bool seq_land(void)
{
  uint32_t t_land = HAL_GetTick();
  float z_cmd = SEQ_HOLD_ALT_M;

  s_tgt_x = 0.0f;
  s_tgt_y = 0.0f;
  s_tgt_yaw = 0.0f;

  printf("[SEQ] LAND ramp z=%dcm -> 0 @ %dcm/s\r\n",
         (int)(SEQ_HOLD_ALT_M * 100.0f), (int)(SEQ_LAND_RATE_MPS * 100.0f));

  /* 1) 斜坡下降（每周期降 0.02m = 0.2m/s） */
  while (z_cmd > 0.0f) {
    if (seq_control_lost()) {
      return false;
    }
    s_tgt_z = z_cmd;
    demo_control_step();
    if (s_safety_abort) {
      return false;
    }
    z_cmd -= SEQ_LAND_RATE_MPS * ((float)DEMO_SEND_PERIOD_MS / 1000.0f);
    osDelay(DEMO_SEND_PERIOD_MS);
  }
  s_tgt_z = 0.0f;

  /* 2) 等触地 */
  t_land = HAL_GetTick();
  for (;;) {
    if (seq_control_lost()) {
      return false;
    }
    demo_control_step();
    if (s_safety_abort) {
      return false;
    }

    if (s_telem_ok && ((s_pose.flying == 0u) || (fabsf(s_pose.z) < 0.03f))) {
      printf("[SEQ] landed z=%dcm flying=%d\r\n",
             (int)(s_pose.z * 100.0f), (int)s_pose.flying);
      break;
    }

    if ((HAL_GetTick() - t_land) >= SEQ_LAND_TIMEOUT_MS) {
      printf("[SEQ] land wait TIMEOUT (z=%dcm flying=%d)\r\n",
             (int)(s_pose.z * 100.0f), (int)s_pose.flying);
      break;
    }

    osDelay(DEMO_SEND_PERIOD_MS);
  }

  printf("[SEQ] stop sending hover\r\n");
  return true;
}

/**
  * @brief  检查控制使能是否被撤销；若撤销则发 5 帧零速度制动并返回 true。
  */
static bool seq_control_lost(void)
{
  if (crazyflie_control_enabled()) {
    return false;
  }
  printf("[SEQ] control disabled -> brake and abort\r\n");
  for (int i = 0; i < 5; i++) {
    demo_send_hover(0.0f, 0.0f, 0.0f);
    osDelay(DEMO_SEND_PERIOD_MS);
  }
  return true;
}

/**
  * @brief  一步外环闭环控制：读位姿 -> 算机体系速度 -> 下发 Hover。
  *
  *   遥测超时 / 未解锁 / 不可飞时输出零速度（保持目标高度 z）。
  *   只在状态变化时打印，避免每周期刷串口。
  */
static void demo_control_step(void)
{
  static bool was_telem_ok = false;
  static bool was_active = false;

  uint32_t now = HAL_GetTick();
  crazyflie_pose_t pose;
  bool have = crazyflie_get_pose(&pose);
  bool telem_ok = have && pose.fresh && ((now - pose.timestamp_ms) < DEMO_TELEM_TIMEOUT_MS);
  bool active = telem_ok && (pose.armed != 0u) && (pose.can_fly != 0u);

  s_pose = pose;
  s_telem_ok = telem_ok;
  s_active = active;

  if (telem_ok != was_telem_ok) {
    if (telem_ok) {
      printf("[DEMO] telemetry OK\r\n");
    } else {
      printf("[DEMO] telemetry timeout -> zero velocity (hold z)\r\n");
    }
    was_telem_ok = telem_ok;
  }
  if (active != was_active) {
    if (active) {
      printf("[DEMO] closed-loop active (armed & canFly)\r\n");
    } else {
      printf("[DEMO] closed-loop paused: wait arm/canFly -> zero velocity\r\n");
    }
    was_active = active;
  }

  float vx_body = 0.0f;
  float vy_body = 0.0f;
  float yawrate_send = 0.0f;

  if (active) {
    /* 安全越界检查：越界后目标锁定为当前位姿，零速度悬停并中止序列 */
    if ((fabsf(pose.x) > SEQ_SAFE_XY_M) || (fabsf(pose.y) > SEQ_SAFE_XY_M) ||
        (pose.z > SEQ_SAFE_Z_MAX_M)) {
      if (!s_safety_abort) {
        s_safety_abort = true;
        s_tgt_x = pose.x;
        s_tgt_y = pose.y;
        s_tgt_z = pose.z;
        s_tgt_yaw = pose.yaw;
        printf("[SEQ] SAFETY ABORT out of bounds (x=%d y=%d z=%d cm) -> hold hover\r\n",
               (int)(pose.x * 100.0f), (int)(pose.y * 100.0f), (int)(pose.z * 100.0f));
      }
    }

    /* 1) 世界系位置误差（到位死区内清零，防抖） */
    float ex = s_tgt_x - pose.x;
    float ey = s_tgt_y - pose.y;
    if (fabsf(ex) < DEMO_POS_DEADBAND_M) {
      ex = 0.0f;
    }
    if (fabsf(ey) < DEMO_POS_DEADBAND_M) {
      ey = 0.0f;
    }

    /* 2) P + 速度阻尼：vx_w / vy_w [m/s]（世界系） */
    float vx_w = DEMO_POS_KP * ex - DEMO_POS_KD * pose.vx;
    float vy_w = DEMO_POS_KP * ey - DEMO_POS_KD * pose.vy;

    /* 合速度限幅（保持方向） */
    float speed = sqrtf(vx_w * vx_w + vy_w * vy_w);
    if (speed > DEMO_VEL_MAX_MPS) {
      float s = DEMO_VEL_MAX_MPS / speed;
      vx_w *= s;
      vy_w *= s;
    }

    /* 3) 偏航角闭环：误差 [-180,180]，输出逆时针为正的角速度（deg/s） */
    float yaw_err = demo_wrap180(s_tgt_yaw - pose.yaw);
    if (fabsf(yaw_err) < DEMO_YAW_DEADBAND_DEG) {
      yaw_err = 0.0f;
    }
    float yaw_rate_ccw = demo_clampf(DEMO_YAW_KP * yaw_err,
                                     -DEMO_YAW_RATE_MAX_DPS, DEMO_YAW_RATE_MAX_DPS);

    /* 4) 世界系 -> 机体系（与 CF 的 !velocity_body 分支同款公式）
     *    body_x =  cos(yaw)*vx_w + sin(yaw)*vy_w
     *    body_y = -sin(yaw)*vx_w + cos(yaw)*vy_w                              */
    float yaw_rad = pose.yaw * DEMO_RAD_PER_DEG;
    float cy = cosf(yaw_rad);
    float sy = sinf(yaw_rad);
    vx_body =  cy * vx_w + sy * vy_w;
    vy_body = -sy * vx_w + cy * vy_w;

    /* 5) CF legacyHoverDecoder 对 yawrate 取负：下发值 = sign * 期望角速度(CCW) */
    yawrate_send = s_yaw_sign * yaw_rate_ccw;
  }

  demo_send_hover(vx_body, vy_body, yawrate_send);
}

/**
  * @brief  发送一个 Hover 命令（高度取当前目标 s_tgt_z）。
  */
static void demo_send_hover(float vx, float vy, float yawrate)
{
  static bool was_failed = false;
  cf_link_status_t st = crazyflie_send_hover(vx, vy, yawrate, s_tgt_z);
  if (st != CF_LINK_OK) {
    /* 只在第一次失败时打印，避免 10Hz 刷串口拖慢系统 */
    if (!was_failed) {
      was_failed = true;
      printf("[DEMO] send hover failed: %d (further failures silenced)\r\n", (int)st);
    }
  } else if (was_failed) {
    was_failed = false;
    printf("[DEMO] send hover recovered\r\n");
  }
}

static float demo_clampf(float v, float lo, float hi)
{
  if (v < lo) {
    return lo;
  }
  if (v > hi) {
    return hi;
  }
  return v;
}

static float demo_wrap180(float deg)
{
  while (deg > 180.0f) {
    deg -= 360.0f;
  }
  while (deg <= -180.0f) {
    deg += 360.0f;
  }
  return deg;
}
