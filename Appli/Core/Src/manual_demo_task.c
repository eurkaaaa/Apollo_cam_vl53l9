/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    manual_demo_task.c
  * @brief   CPX 链路任务 + N6 外环闭环 + 视觉反应式避障（复现论文 Algorithm 2）
  *
 * 任务（MS_TAKEOFF -> MS_NAV -> MS_HOLD -> MS_LAND）：
 *   1) 等待 cfclient 控制使能 + Arm/canFly + 遥测；先垂直起飞到 0.5m 并稳定 0.5s；
 *   2) 反应式导航：目标点 (x=+5m, y=0, z=0.5m)——上电朝向为 +x 正前方；
 *      依据 SSD 检测结果按论文 "AI and Vision based Autonomous Navigation of
 *      Nano-Drones in Partially-Known Environments" Algorithm 2 计算
 *        vd       纵向(机头前向)速度指令 [m/s]
 *        yaw_rate 偏航角速度指令 [deg/s，逆时针为正]
 *      经 CPX-UART Hover (ID=5) 每 100ms 下发给 CF（持续喂看门狗）。
 *      规划器以 200ms 周期更新（论文 dt=0.2s）；
 *      注意：本机单帧 SSD 推理约 3s（检测延迟≈3s），因此 vmax 已降到 0.15m/s
 *      （一帧周期内最多前进约 45cm）、偏航角速度上限 30°/s，检测结果有效期
 *      放宽到 4s；若视觉流超过 6s 无新帧则原地悬停等待（不盲飞）。
 *   3) 到达目标 20cm 内 -> MS_HOLD：切回位置 P/PD 闭环定点悬停 1s；
 *   4) MS_LAND：自动安全降落——以 0.20m/s 斜坡把高度指令从 0.5m 降到 0，
 *      期间继续位置闭环保持 xy；z=0 后等 CF 报 flying=0 或高度 <3cm
 *      （最长 8s 超时）即打印 landed 并停止下发 hover。
 *
 * 论文算法要素（参数宏见下）：
 *   障碍物 = 图像中置信度最高且 >0.5 的检测（SSD MobileNetV2，归一化坐标；
 *            任意 COCO 类别都算障碍，未检出目标不处理）；
 *   BB 水平各膨胀 20px/320px=0.0625；膨胀后 BB 必须与图像中心竖线相交才触发；
 *   collision_risk = clamp((w - 0.20)/(0.80 - 0.20), 0, 1)（按 BB 归一化宽）；
 *   St_raw = (collision_risk - 1)^2，α=0.5 低通；
 *   vrep_raw = ±kvel * WoI / 0.5（向障碍物占得少的一半图像转；WoI=该半平面内
 *             障碍膨胀 BB 的宽度，归一化），β=0.5 低通；
 *   vd = min(vmax, dist * St * (1 - |psi_r|/180°))；
 *   psi_rep = atan2(vrep, vd)；
 *   yaw_rate = clamp((psi_r*St + psi_rep)/dt, ±30°/s)。
 *   注：论文公式写作 |psi_r/180 - 1|，对带符号 psi_r 不对称；此处按对称形式
 *   1 - |psi_r|/180（psi_r=0 时系数 1，±180° 时 0）实现，见交付说明。
 *
 * 安全策略：
 *   - 未使能/遥测超时/未 arm/不可飞：零速度（hold_z=0.5），不前进；
 *   - 越界保护：x<-1m 或 x>6m 或 |y|>2m 或 z>1.2m -> MS_ABORT 就地悬停保持；
 *   - 控制使能撤销：5 帧零速度制动并停止下发；
 *   - 绕过障碍后重新指向目标（psi_r 项始终存在，St 恢复后前向速度回升）。
 ******************************************************************************
 */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "cmsis_os2.h"
#include "crazyflie_link.h"
#include "app_x-cube-ai.h"
#include "main.h"
#include "usart.h"       /* huart7：轮询调试用 */
#include <math.h>
#include <stdio.h>
#include "app_log.h"

/* Private define ------------------------------------------------------------*/
/* ---- 周期与超时 ---- */
#define DEMO_SEND_PERIOD_MS    100u     /* 控制/下发周期 10Hz（CF 看门狗 2s，遥测 20Hz） */
#define DEMO_TELEM_TIMEOUT_MS  300u     /* 遥测超时阈值（ms） */

/* ---- 位置保持外环（起飞/到点悬停/安全中止用，已在验证序列中调好）---- */
#define DEMO_POS_KP            1.0f     /* 位置 -> 速度 比例 [1/s] */
#define DEMO_POS_KD            0.30f    /* 速度阻尼（抑制超调） */
#define DEMO_VEL_MAX_MPS       0.25f    /* 水平速度限幅 [m/s] */
#define DEMO_POS_DEADBAND_M    0.02f    /* 位置到位死区 [m] */
#define DEMO_YAW_KP            1.5f     /* 偏航角 -> 偏航角速度 比例 [1/s] */
#define DEMO_YAW_RATE_MAX_DPS  45.0f    /* 偏航角速度限幅 [deg/s] */
#define DEMO_YAW_DEADBAND_DEG  2.0f     /* 偏航到位死区 [deg] */

/* ---- 飞行任务 ---- */
#define NAV_TARGET_X_M         3.0f     /* 目标点：起飞点正前方 5m（世界系，上电朝向为 +x） */
#define NAV_TARGET_Y_M         0.0f
#define NAV_ALT_M              0.50f    /* 绝对高度（CF 用 ToF 保持） */
#define NAV_REACH_R_M          0.20f    /* 到达判定半径 [m] */
#define NAV_TAKEOFF_Z_TOL_M    0.08f    /* 起飞到位：高度容差 */
#define NAV_TAKEOFF_XY_TOL_M   0.15f    /* 起飞到位：水平容差 */
#define NAV_TAKEOFF_SETTLE_MS  500u     /* 到位后稳定持续时间 */
#define NAV_HOLD_SETTLE_MS     1000u    /* 到点后悬停稳定时间，随后自动降落 */
#define NAV_LAND_RATE_MPS      0.20f    /* 自动降落斜坡速度 [m/s] */
#define NAV_LAND_TOUCH_Z_M     0.03f    /* 判定已落地的估计高度 [m] */
#define NAV_LAND_TOUCH_TIMEOUT_MS 8000u /* z 指令到 0 后等待落地的超时 */
#define NAV_SAFE_X_MIN_M       (-1.0f)  /* 安全边界 */
#define NAV_SAFE_X_MAX_M       (NAV_TARGET_X_M + 1.0f)
#define NAV_SAFE_Y_MAX_M       2.0f
#define NAV_SAFE_Z_MAX_M       1.20f
#define NAV_LOG_PERIOD_MS      1000u    /* 导航状态日志周期（节流） */

/* ---- 反应式规划器（论文参数，见文件头注释）---- */
#define RP_KVEL                1.5f     /* 斥力强度（论文实验最优 kvel=1.5） */
#define RP_ALPHA               0.5f     /* 安全因子低通系数（论文 α=0.5） */
#define RP_BETA                0.5f     /* 斥力速度低通系数（论文 β=0.5） */
#define RP_DT_S                0.2f     /* 论文 dt=0.2s（命令更新周期） */
#define RP_VMAX_MPS            0.15f    /* 最大前向速度：论文 1.0m/s；本机单帧推理约 3s，
                                         * 取 0.15m/s（一帧周期约前进 45cm） */
#define RP_YAW_RATE_MAX_DPS    30.0f    /* 偏航角速度限幅：论文 60°/s，3s 延迟下减半 */
#define RP_MARGIN_NORM         (20.0f / 320.0f)  /* 20px/320px 膨胀边距（归一化） */
#define RP_W_MIN_NORM          0.20f    /* 参与风险计算的宽度下限（20% W） */
#define RP_W_MAX_NORM          0.80f    /* 参与风险计算的宽度上限（80% W） */
#define RP_CONF_THRESH         0.50f    /* 检测置信度阈值（论文 0.5） */
#define RP_DET_MAX_AGE_MS      4000u    /* 检测结果有效期：覆盖单帧推理约 3s + 余量 */
#define RP_VISION_TIMEOUT_MS   6000u    /* 视觉流超过此时间无新帧 -> 悬停等待（不盲飞） */
#define RP_PERIOD_MS           200u     /* 规划器更新周期（= 论文 dt） */
#define RP_PI_F                3.14159265358979f
#define RP_RAD2DEG             57.29577951308232f
#define RP_DEG2RAD             0.017453292519943295f

/* Private typedef -----------------------------------------------------------*/
typedef enum {
    MS_TAKEOFF = 0,
    MS_NAV,
    MS_HOLD,      /* 到点悬停稳定，随后自动降落 */
    MS_LAND,      /* 自动斜坡降落 + 触地判定 */
    MS_ABORT      /* 越界保护：就地悬停 */
} mission_state_t;

typedef struct {
    float vd;                 /* 纵向速度指令 [m/s]（机头前向） */
    float yawrate_ccw_dps;    /* 偏航角速度指令 [deg/s]（逆时针为正） */
    float st;                 /* 平滑后的安全因子 */
    float vrep;               /* 平滑后的斥力速度 */
    float psi_r_deg;          /* 目标方位相对机头角 [deg]（左正） */
    float dist_m;             /* 到目标距离 [m] */
    bool  obstacle;           /* 有满足阈值且未过期的检测 */
    bool  critical;           /* 该障碍落入临界 FOV */
    bool  vision_ok;          /* 视觉流未超时（有新帧） */
    int   cls;                /* 障碍类别 */
    int   conf;               /* 置信度 x100 */
    int   cx;                 /* 中心 x x100（归一化 0..1） */
    int   w;                  /* 宽 x100 */
} rp_out_t;

/* Private variables ---------------------------------------------------------*/
static float s_yaw_sign = -1.0f;   /* hover yawrate = s_yaw_sign * yaw_rate_ccw（CF 解码取负，默认 -1） */

/* 最近一次轮询的状态快照 */
static crazyflie_pose_t s_pose;
static bool s_telem_ok = false;
static bool s_active = false;

/* 任务状态机 */
static mission_state_t s_state = MS_TAKEOFF;
static float s_hold_x = 0.0f;
static float s_hold_y = 0.0f;
static float s_hold_z = NAV_ALT_M;
static float s_hold_yaw = 0.0f;

/* 规划器低通状态 */
static float rp_safety = 1.0f;
static float rp_vrep = 0.0f;
static rp_out_t s_plan;

/* Private function prototypes ----------------------------------------------*/
static void  poll_state(void);
static void  demo_send_hover(float vx, float vy, float yawrate, float z_cmd);
static void  hold_step(float tx, float ty, float tz, float tyaw);
static float demo_clampf(float v, float lo, float hi);
static float demo_wrap180(float deg);
static float demo_minf(float a, float b);
static float demo_maxf(float a, float b);
static void  rp_reset(void);
static void  rp_step(float px, float py, float pyaw_deg, float tx, float ty, rp_out_t *out);
static bool  nav_out_of_bounds(void);

/**
  * @brief  任务入口：等控制使能 -> 起飞 -> 反应式避障导航到 5m 目标 -> 悬停保持。
  */
void ManualDemoTask(void *argument)
{
  (void)argument;

  printf("[NAV] ManualDemoTask start\r\n");

  /* 初始化通信层：启动 UART7 DMA 接收 + TX 服务任务。
   * FF 00 同步握手、CTR 回令、控制位 ACK 都由通信层内部任务自动处理。 */
  crazyflie_link_init();

  /* ---- 等待控制使能位：GUI(cfclient) 下发前不飞 ---- */
  printf("[NAV] waiting for control enable from cfclient...\r\n");
  bool synced_printed = false;
  while (!crazyflie_control_enabled()) {
    if (!synced_printed && crazyflie_link_synced()) {
      printf("[NAV] CPX-UART synced with CF (FF 00 handshake done)\r\n");
      synced_printed = true;
    }
    osDelay(20);
  }
  printf("[NAV] control enabled\r\n");

  osDelay(300);

  s_state = MS_TAKEOFF;
  s_hold_x = 0.0f;
  s_hold_y = 0.0f;
  s_hold_z = NAV_ALT_M;
  s_hold_yaw = 0.0f;
  rp_reset();

  printf("[NAV] mission: target (%d,%d)cm alt=%dcm vmax=%dcm/s kvel=%d/%d\r\n",
         (int)(NAV_TARGET_X_M * 100.0f), (int)(NAV_TARGET_Y_M * 100.0f),
         (int)(NAV_ALT_M * 100.0f), (int)(RP_VMAX_MPS * 100.0f),
         (int)(RP_KVEL * 10.0f), 10);

  uint32_t last_planner_ms = 0u;
  uint32_t last_log_ms = 0u;
  uint32_t takeoff_ok_ms = 0u;
  bool takeoff_stable = false;
  bool have_plan = false;
  uint32_t hold_ms = 0u;          /* 进入 MS_HOLD 的时刻 */
  float    land_z = NAV_ALT_M;    /* 自动降落中的高度指令（逐拍斜坡下降） */
  uint32_t land_zero_ms = 0u;     /* land_z 降到 0 的时刻（触地超时基准） */

  for (;;) {
    /* 控制位被撤销：先短促发零速度刹停，再停止下发 */
    if (!crazyflie_control_enabled()) {
      float z_brake = NAV_ALT_M;
      if (s_state == MS_LAND) {
        z_brake = land_z;          /* 降落中撤销：保持当前高度指令，不要拉回 0.5m */
      } else if (s_state == MS_ABORT) {
        z_brake = s_hold_z;
      }
      printf("[NAV] control disabled -> brake and stop\r\n");
      for (int i = 0; i < 5; i++) {
        poll_state();
        demo_send_hover(0.0f, 0.0f, 0.0f, z_brake);
        osDelay(DEMO_SEND_PERIOD_MS);
      }
      for (;;) {
        osDelay(1000);
      }
    }

    osDelay(DEMO_SEND_PERIOD_MS);
    uint32_t now = HAL_GetTick();
    poll_state();

    switch (s_state) {
      /* ------------------------------------------------------------ */
      case MS_TAKEOFF:
        /* 垂直起飞并稳定在 0.5m 悬停（位置 P/PD 闭环 + CF 高度环） */
        hold_step(0.0f, 0.0f, NAV_ALT_M, 0.0f);
        if (s_active && s_telem_ok) {
          bool ok = (fabsf(s_pose.z - NAV_ALT_M) < NAV_TAKEOFF_Z_TOL_M) &&
                    (fabsf(s_pose.x) < NAV_TAKEOFF_XY_TOL_M) &&
                    (fabsf(s_pose.y) < NAV_TAKEOFF_XY_TOL_M);
          if (ok) {
            if (!takeoff_stable) {
              takeoff_stable = true;
              takeoff_ok_ms = now;
            }
            if ((now - takeoff_ok_ms) >= NAV_TAKEOFF_SETTLE_MS) {
              s_state = MS_NAV;
              rp_reset();
              have_plan = false;
              last_planner_ms = now - RP_PERIOD_MS;  /* 下一拍立刻规划 */
              last_log_ms = now;
              printf("[NAV] takeoff done -> reactive navigation\r\n");
            }
          } else {
            takeoff_stable = false;
          }
        } else {
          takeoff_stable = false;
        }
        break;

      /* ------------------------------------------------------------ */
      case MS_NAV:
        if (!s_active || !s_telem_ok) {
          demo_send_hover(0.0f, 0.0f, 0.0f, NAV_ALT_M);
          break;
        }

        if (nav_out_of_bounds()) {
          s_hold_x = s_pose.x;
          s_hold_y = s_pose.y;
          s_hold_z = s_pose.z;
          s_hold_yaw = s_pose.yaw;
          s_state = MS_ABORT;
          printf("[NAV] SAFETY ABORT out of bounds (x=%d y=%d z=%d cm) -> hold\r\n",
                 (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f),
                 (int)(s_pose.z * 100.0f));
          hold_step(s_hold_x, s_hold_y, s_hold_z, s_hold_yaw);
          break;
        }

        {
          float ddx = NAV_TARGET_X_M - s_pose.x;
          float ddy = NAV_TARGET_Y_M - s_pose.y;
          float dist = sqrtf(ddx * ddx + ddy * ddy);
          if (dist < NAV_REACH_R_M) {
            s_hold_x = NAV_TARGET_X_M;
            s_hold_y = NAV_TARGET_Y_M;
            s_hold_z = NAV_ALT_M;
            s_hold_yaw = s_pose.yaw;
            s_state = MS_HOLD;
            hold_ms = now;
            printf("[NAV] TARGET REACHED x=%d y=%d z=%d cm -> hover 1s then auto land\r\n",
                   (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f),
                   (int)(s_pose.z * 100.0f));
            hold_step(s_hold_x, s_hold_y, s_hold_z, s_hold_yaw);
            break;
          }
        }

        if ((now - last_planner_ms) >= RP_PERIOD_MS) {
          rp_step(s_pose.x, s_pose.y, s_pose.yaw,
                  NAV_TARGET_X_M, NAV_TARGET_Y_M, &s_plan);
          last_planner_ms = now;
          have_plan = true;
        }

        if (have_plan) {
          /* 纵向速度=vd（vy=0），偏航角速度带符号下发 */
          demo_send_hover(s_plan.vd, 0.0f,
                          s_yaw_sign * s_plan.yawrate_ccw_dps, NAV_ALT_M);
        } else {
          demo_send_hover(0.0f, 0.0f, 0.0f, NAV_ALT_M);
        }

        if ((now - last_log_ms) >= NAV_LOG_PERIOD_MS) {
          last_log_ms = now;
          printf("[NAV] x=%d y=%d z=%d d=%dcm vd=%dcm/s w=%d St=%d vrep=%d "
                 "obs=%d(cl%d c%d cx%d w%d) crit=%d vis=%d\r\n",
                 (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f),
                 (int)(s_pose.z * 100.0f),
                 (int)(s_plan.dist_m * 100.0f),
                 (int)(s_plan.vd * 100.0f),
                 (int)(s_plan.yawrate_ccw_dps),
                 (int)(s_plan.st * 100.0f),
                 (int)(s_plan.vrep * 10.0f),
                 (int)s_plan.obstacle, s_plan.cls, s_plan.conf,
                 s_plan.cx, s_plan.w, (int)s_plan.critical,
                 (int)s_plan.vision_ok);
        }
        break;

      /* ------------------------------------------------------------ */
      case MS_HOLD:
        /* 到点后先稳定悬停 NAV_HOLD_SETTLE_MS，再进入自动安全降落 */
        hold_step(s_hold_x, s_hold_y, NAV_ALT_M, s_hold_yaw);
        if ((now - hold_ms) >= NAV_HOLD_SETTLE_MS) {
          s_state = MS_LAND;
          land_z = NAV_ALT_M;
          land_zero_ms = 0u;
          last_log_ms = now;
          printf("[NAV] auto landing: ramp down %dcm/s from %dcm\r\n",
                 (int)(NAV_LAND_RATE_MPS * 100.0f), (int)(NAV_ALT_M * 100.0f));
        }
        break;

      /* ------------------------------------------------------------ */
      case MS_LAND:
        /* 斜坡下降：每 100ms 高度指令降低 2cm（0.20m/s）；期间 xy 继续位置闭环 */
        if (s_active && s_telem_ok) {
          if (land_z > 0.0f) {
            land_z -= NAV_LAND_RATE_MPS * ((float)DEMO_SEND_PERIOD_MS / 1000.0f);
            if (land_z < 0.0f) {
              land_z = 0.0f;
            }
          } else if (land_zero_ms == 0u) {
            land_zero_ms = now;
          }
        }
        hold_step(s_hold_x, s_hold_y, land_z, s_hold_yaw);

        if (land_z <= 0.0f) {
          bool touched  = s_telem_ok && ((s_pose.flying == 0u) || (s_pose.z < NAV_LAND_TOUCH_Z_M));
          bool timeout  = (land_zero_ms != 0u) &&
                          ((now - land_zero_ms) >= NAV_LAND_TOUCH_TIMEOUT_MS);
          if (touched || timeout) {
            printf("[NAV] landed z=%dcm flying=%d (%s) -> stop hover\r\n",
                   (int)(s_pose.z * 100.0f), (int)s_pose.flying,
                   timeout ? "touch timeout" : "touchdown");
            for (;;) {
              osDelay(1000);   /* 已落地：停止下发 hover，任务空转 */
            }
          }
        }
        if ((now - last_log_ms) >= NAV_LOG_PERIOD_MS) {
          last_log_ms = now;
          printf("[NAV] landing zcmd=%dcm z=%dcm flying=%d\r\n",
                 (int)(land_z * 100.0f), (int)(s_pose.z * 100.0f),
                 (int)s_pose.flying);
        }
        break;

      /* ------------------------------------------------------------ */
      case MS_ABORT:
      default:
        hold_step(s_hold_x, s_hold_y, s_hold_z, s_hold_yaw);
        break;
    }
  }
}

/**
  * @brief  轮询遥测与解锁状态（每 100ms 一次），状态变化时打印一次。
  */
static void poll_state(void)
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
      printf("[NAV] telemetry OK\r\n");
    } else {
      printf("[NAV] telemetry timeout -> zero velocity (hold z)\r\n");
    }
    was_telem_ok = telem_ok;
  }
  if (active != was_active) {
    if (active) {
      printf("[NAV] closed-loop active (armed & canFly)\r\n");
    } else {
      printf("[NAV] closed-loop paused: wait arm/canFly -> zero velocity\r\n");
    }
    was_active = active;
  }
}

/**
  * @brief  位置保持一步（P + 速度阻尼，世界系->机体系），用于起飞/到点/中止。
  */
static void hold_step(float tx, float ty, float tz, float tyaw)
{
  float vx_body = 0.0f;
  float vy_body = 0.0f;
  float yawrate_send = 0.0f;

  if (s_active && s_telem_ok) {
    /* 1) 世界系位置误差（到位死区内清零） */
    float ex = tx - s_pose.x;
    float ey = ty - s_pose.y;
    if (fabsf(ex) < DEMO_POS_DEADBAND_M) {
      ex = 0.0f;
    }
    if (fabsf(ey) < DEMO_POS_DEADBAND_M) {
      ey = 0.0f;
    }

    /* 2) P + 速度阻尼 */
    float vx_w = DEMO_POS_KP * ex - DEMO_POS_KD * s_pose.vx;
    float vy_w = DEMO_POS_KP * ey - DEMO_POS_KD * s_pose.vy;

    /* 合速度限幅 */
    float speed = sqrtf(vx_w * vx_w + vy_w * vy_w);
    if (speed > DEMO_VEL_MAX_MPS) {
      float s = DEMO_VEL_MAX_MPS / speed;
      vx_w *= s;
      vy_w *= s;
    }

    /* 3) 偏航闭环 */
    float yaw_err = demo_wrap180(tyaw - s_pose.yaw);
    if (fabsf(yaw_err) < DEMO_YAW_DEADBAND_DEG) {
      yaw_err = 0.0f;
    }
    float yaw_rate_ccw = demo_clampf(DEMO_YAW_KP * yaw_err,
                                     -DEMO_YAW_RATE_MAX_DPS, DEMO_YAW_RATE_MAX_DPS);

    /* 4) 世界系 -> 机体系 */
    float yaw_rad = s_pose.yaw * RP_DEG2RAD;
    float cy = cosf(yaw_rad);
    float sy = sinf(yaw_rad);
    vx_body =  cy * vx_w + sy * vy_w;
    vy_body = -sy * vx_w + cy * vy_w;

    /* 5) yawrate 下发符号 */
    yawrate_send = s_yaw_sign * yaw_rate_ccw;
  }

  demo_send_hover(vx_body, vy_body, yawrate_send, tz);
}

/**
  * @brief  发送一个 Hover 命令（高度为 z_cmd 绝对高度）。
  */
static void demo_send_hover(float vx, float vy, float yawrate, float z_cmd)
{
  static bool was_failed = false;
  cf_link_status_t st = crazyflie_send_hover(vx, vy, yawrate, z_cmd);
  if (st != CF_LINK_OK) {
    /* 只在第一次失败时打印，避免 10Hz 刷串口拖慢系统 */
    if (!was_failed) {
      was_failed = true;
      printf("[NAV] send hover failed: %d (further failures silenced)\r\n", (int)st);
    }
  } else if (was_failed) {
    was_failed = false;
    printf("[NAV] send hover recovered\r\n");
  }
}

/* ========================================================================== */
/* 反应式规划器（论文 Algorithm 2）                                            */
/* ========================================================================== */

static void rp_reset(void)
{
  rp_safety = 1.0f;
  rp_vrep = 0.0f;
}

/**
  * @brief  运行一步反应式规划（每 200ms 调用一次）。
  * @param  px,py     无人机估计位置 [m]（世界系）
  * @param  pyaw_deg  无人机估计偏航角 [deg]，逆时针为正
  * @param  tx,ty     目标点 [m]（世界系）
  * @param  out       规划输出 + 诊断快照
  */
static void rp_step(float px, float py, float pyaw_deg, float tx, float ty, rp_out_t *out)
{
  uint32_t now = HAL_GetTick();

  /* ---- 0) 视觉链路活性：超过 RP_VISION_TIMEOUT_MS 无新推理帧 -> 原地悬停 ----
   * 单帧推理约 3s；若 ProcessTask/NPU 卡死，不能带着过期检测盲飞。 */
  static bool vision_was_ok = true;
  uint32_t last_frame = AI_GetLastFrameTick();
  bool vision_ok = (last_frame != 0u) && ((now - last_frame) <= RP_VISION_TIMEOUT_MS);
  if (vision_ok != vision_was_ok) {
    vision_was_ok = vision_ok;
    if (vision_ok) {
      printf("[NAV] vision stream recovered\r\n");
    } else {
      printf("[NAV] vision stream stalled (>%dms no frame) -> hover\r\n",
             (int)RP_VISION_TIMEOUT_MS);
    }
  }
  if (!vision_ok) {
    float dx0 = tx - px;
    float dy0 = ty - py;
    out->vd = 0.0f;
    out->yawrate_ccw_dps = 0.0f;
    out->st = rp_safety;
    out->vrep = rp_vrep;
    out->psi_r_deg = 0.0f;
    out->dist_m = sqrtf(dx0 * dx0 + dy0 * dy0);
    out->obstacle = false;
    out->critical = false;
    out->vision_ok = false;
    out->cls = 0;
    out->conf = 0;
    out->cx = 0;
    out->w = 0;
    return;
  }

  /* ---- 1) 取最高置信度检测（论文 Algorithm 1，任意类别都算障碍）---- */
  od_pp_outBuffer_t det;
  uint32_t det_ts = 0u;
  bool det_ok = AI_GetBestDetection(&det, &det_ts, RP_CONF_THRESH);
  if (det_ok && ((now - det_ts) > RP_DET_MAX_AGE_MS)) {
    det_ok = false;   /* 视觉结果过期：按无障碍处理 */
  }

  /* ---- 2) 碰撞风险 + 斥力（仅当膨胀 BB 与中心竖线相交）---- */
  float coll = 0.0f;       /* collrisk in [0,1] */
  float vrep_raw = 0.0f;   /* repulsive velocity（带方向：左正右负） */
  bool crit = false;

  if (det_ok) {
    float halfw = det.width * 0.5f;
    float xmin = det.x_center - halfw;
    float xmax = det.x_center + halfw;

    /* 水平各膨胀 20px（归一化为 20/320）：膨胀后 BB 是否跨过图像中心竖线 */
    float xmin_i = xmin - RP_MARGIN_NORM;
    float xmax_i = xmax + RP_MARGIN_NORM;
    if ((xmin_i <= 0.5f) && (xmax_i >= 0.5f)) {
      crit = true;

      /* 碰撞风险：宽度 20%W -> 0，80%W -> 1 */
      coll = (det.width - RP_W_MIN_NORM) / (RP_W_MAX_NORM - RP_W_MIN_NORM);
      coll = demo_clampf(coll, 0.0f, 1.0f);

      /* 膨胀 BB 落在左右半平面的宽度 */
      float left_w  = demo_minf(xmax_i, 0.5f) - xmin_i;
      float right_w = xmax_i - demo_maxf(xmin_i, 0.5f);
      left_w  = demo_clampf(left_w,  0.0f, 0.5f);
      right_w = demo_clampf(right_w, 0.0f, 0.5f);

      /* 转向障碍物占得更少（自由空间更多）的一半：
       * 左半障碍少 -> 向左转（+yaw）；右半障碍少 -> 向右转（-yaw）。
       * 斥力大小 = kvel * WoI / (W/2)。 */
      if (left_w <= right_w) {
        vrep_raw =  RP_KVEL * (left_w  / 0.5f);
      } else {
        vrep_raw = -RP_KVEL * (right_w / 0.5f);
      }
    }
  }

  /* ---- 3) 低通：安全因子 St、斥力 vrep（论文 α=0.5，β=0.5）---- */
  float st_raw = (coll - 1.0f) * (coll - 1.0f);           /* (collrisk - 1)^2 */
  rp_safety = RP_ALPHA * st_raw + (1.0f - RP_ALPHA) * rp_safety;
  rp_vrep   = RP_BETA * vrep_raw + (1.0f - RP_BETA) * rp_vrep;

  /* ---- 4) 目标方向相对机头角 psi_r 与距离 ---- */
  float dx = tx - px;
  float dy = ty - py;
  float dist = sqrtf(dx * dx + dy * dy);
  float psi_r = atan2f(dy, dx) - (pyaw_deg * RP_DEG2RAD);
  while (psi_r >  RP_PI_F) psi_r -= 2.0f * RP_PI_F;
  while (psi_r <= -RP_PI_F) psi_r += 2.0f * RP_PI_F;

  /* 朝向因子：1 - |psi_r|/180（0..1，机头正对目标=1，背对=0） */
  float hf = 1.0f - (fabsf(psi_r) * RP_RAD2DEG) / 180.0f;
  hf = demo_clampf(hf, 0.0f, 1.0f);

  /* ---- 5) 期望纵向速度 vd ---- */
  float vd = dist * rp_safety * hf;
  vd = demo_clampf(vd, 0.0f, RP_VMAX_MPS);

  /* ---- 6) 斥力偏航 psi_rep 与期望偏航角速度 ---- */
  float psi_rep = atan2f(rp_vrep, vd);
  float yawrate = (psi_r * rp_safety + psi_rep) / RP_DT_S * RP_RAD2DEG;
  yawrate = demo_clampf(yawrate, -RP_YAW_RATE_MAX_DPS, RP_YAW_RATE_MAX_DPS);

  /* ---- 7) 输出 ---- */
  out->vd = vd;
  out->yawrate_ccw_dps = yawrate;
  out->st = rp_safety;
  out->vrep = rp_vrep;
  out->psi_r_deg = psi_r * RP_RAD2DEG;
  out->dist_m = dist;
  out->obstacle = det_ok;
  out->critical = crit;
  out->vision_ok = true;
  if (det_ok) {
    out->cls  = (int)det.class_index;
    out->conf = (int)(det.conf * 100.0f);
    out->cx   = (int)(det.x_center * 100.0f);
    out->w    = (int)(det.width * 100.0f);
  } else {
    out->cls = 0;
    out->conf = 0;
    out->cx = 0;
    out->w = 0;
  }
}

static bool nav_out_of_bounds(void)
{
  if (s_pose.x < NAV_SAFE_X_MIN_M || s_pose.x > NAV_SAFE_X_MAX_M) {
    return true;
  }
  if (fabsf(s_pose.y) > NAV_SAFE_Y_MAX_M) {
    return true;
  }
  if (s_pose.z > NAV_SAFE_Z_MAX_M) {
    return true;
  }
  return false;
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

static float demo_minf(float a, float b)
{
  return (a < b) ? a : b;
}

static float demo_maxf(float a, float b)
{
  return (a > b) ? a : b;
}
