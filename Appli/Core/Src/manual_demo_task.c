/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    manual_demo_task.c
  * @brief   CPX 链路任务 + N6 外环闭环 + 视觉反应式避障（复现论文 Algorithm 2）
  *
 * 任务（MS_TAKEOFF -> MS_NAV -> MS_HOLD -> MS_LAND）：
 *   1) 等待 cfclient 控制使能 + Arm/canFly + 遥测；先垂直起飞到 0.5m 并稳定 0.5s；
 *   2) 反应式导航：按航点表 s_route[] 依次飞行（默认 3 个航点，总长约 9.6m，
 *      适配 6m×6m 场地；上电朝向为 +x 正前方，+y 向左）；
 *      依据 SSD 检测结果按论文 "AI and Vision based Autonomous Navigation of
 *      Nano-Drones in Partially-Known Environments" Algorithm 2 计算
 *        vd       纵向(机头前向)速度指令 [m/s]
 *        yaw_rate 偏航角速度指令 [deg/s，逆时针为正]
 *      经 CPX-UART Hover (ID=5) 每 100ms 下发给 CF（持续喂看门狗）。
 *      规划器以 200ms 周期更新（论文 dt=0.2s）；
 *      注意：本机单帧 SSD 推理约 3s（检测延迟≈3s），因此 vmax 已降到 0.15m/s
 *      （一帧周期内最多前进约 45cm）、偏航角速度上限 30°/s，检测结果有效期
 *      放宽到 4s；若视觉流超过 6s 无新帧则原地悬停等待（不盲飞）。
 *   3) 到达末航点 20cm 内 -> MS_HOLD：切回位置 P/PD 闭环定点悬停 1s；
 *      中间航点进入 35cm 内直接切到下一个航点（不悬停、不减速），并重置规划器/避障锁存；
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
 * 反应式避障增强（仍为纯视觉反应式，不引入位置航点/路径规划）：
 *   - 多检测（最多 8 个）：按全部检测在中心走廊的占用选自由侧；
 *   - 中心带触发 + 宽走廊滞回（±24px 触发，±42px 退出）；
 *   - 短时锁存 IDLE->TURN->PASS->IDLE：触发后锁定一侧转 25~55°，
 *     期间屏蔽 psi_r 回拉并叠加侧向速度，再保持航向直行；
 *     新视觉帧确认障碍离开走廊、或超时后恢复论文目标导向律。
 *     解决原实现"BB 一离中心线就被 psi_r 拉回"的极限环（只会微微偏移）。
 *
 * 安全策略：
 *   - 未使能/遥测超时/未 arm/不可飞：零速度（hold_z=0.5），不前进；
 *   - 越界保护：x<-0.6m 或 x>5.0m 或 y<-2.5m 或 y>2.5m 或 z>1.2m -> MS_ABORT 就地悬停保持；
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

/* ---- 飞行任务 ----
 * 6m×6m 场地多航点巡线（避障仍为纯反应式：每段航点之间仍由视觉触发 TURN/PASS）：
 *   起飞点放在场地“近边中点内侧 0.7m”，上电时机头朝向场地对面（+x 正前方，
 *   +y 向左）。此时场地在机体世界系里约为 x∈[-0.7, 5.3]，y∈[-3.0, 3.0]。
 *   航线 = 去程 4.3m -> 左转横移 1.6m -> 返程 3.7m，总里程约 9.6m（原单点 3m 的 3.2 倍）。
 *   修改航线只需改 s_route[]；NAV_SAFE_* 需对航点外扩 >=0.6m 余量（越界会就地悬停）。 */
#define NAV_ALT_M              0.50f    /* 绝对高度（CF 用 ToF 保持） */
#define NAV_REACH_R_M          0.20f    /* 末航点到达判定半径 [m] */
#define NAV_WP_R_M             0.35f    /* 中间航点切换半径 [m]（避免到点减速/绕圈） */
#define NAV_TAKEOFF_Z_TOL_M    0.08f    /* 起飞到位：高度容差 */
#define NAV_TAKEOFF_XY_TOL_M   0.15f    /* 起飞到位：水平容差 */
#define NAV_TAKEOFF_SETTLE_MS  500u     /* 到位后稳定持续时间 */
#define NAV_HOLD_SETTLE_MS     1000u    /* 到点后悬停稳定时间，随后自动降落 */
#define NAV_LAND_RATE_MPS      0.20f    /* 自动降落斜坡速度 [m/s] */
#define NAV_LAND_TOUCH_Z_M     0.03f    /* 判定已落地的估计高度 [m] */
#define NAV_LAND_TOUCH_TIMEOUT_MS 8000u /* z 指令到 0 后等待落地的超时 */
#define NAV_SAFE_X_MIN_M       (-0.6f)  /* 安全边界（6×6 场地，留 ~0.5m 余量） */
#define NAV_SAFE_X_MAX_M       5.0f
#define NAV_SAFE_Y_MIN_M       (-2.5f)
#define NAV_SAFE_Y_MAX_M       2.5f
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
#define RP_MARGIN_NORM         (30.0f / 320.0f)  /* 30px/320px 膨胀边距（原 20px，提前反应） */
#define RP_W_MIN_NORM          0.20f    /* 参与风险计算的宽度下限（20% W） */
#define RP_W_MAX_NORM          0.80f    /* 参与风险计算的宽度上限（80% W） */
#define RP_CONF_THRESH         0.50f    /* 检测置信度阈值（论文 0.5） */
#define RP_DET_MAX_AGE_MS      3000u    /* 检测结果有效期（实测单帧约 1.9~2.5s + 余量） */
#define RP_VISION_TIMEOUT_MS   6000u    /* 视觉流超过此时间无新帧 -> 悬停等待（不盲飞） */
#define RP_PERIOD_MS           200u     /* 规划器更新周期（= 论文 dt） */

/* ---- 反应式避障机动（纯视觉触发 + 短时锁存，不依赖位置航点）----
 * 问题：原实现只在 BB 跨中心线瞬间给偏航，BB 一离中心线 psi_r 立刻把机头拉回，
 *       净侧移只有几毫米，形成极限环。现在改为三阶段短时锁存：
 *   IDLE --(中心带内出现障碍)--> TURN（朝自由侧转到 turn_deg）
 *        --> PASS（保持航向直行，侧向微移）--(新帧确认障碍离开走廊/超时)--> IDLE
 * 期间屏蔽 psi_r 回拉，不动用位置闭环；全部判断只依赖当前视觉帧与罗盘航向。 */
#define RP_AVOID_DETS          8u       /* 参与避障评估的最大检测数（按 conf 降序） */
#define RP_BAND_HALF           0.075f   /* 触发走廊半宽（归一化，中心 ±24px） */
#define RP_BAND_HALF_OUT       0.130f   /* 退出走廊半宽（滞回，±42px） */
#define RP_AVOID_TURN_DPS      45.0f    /* TURN 阶段偏航角速度（原 30°/s） */
#define RP_AVOID_TURN_MIN_DEG  25.0f    /* 最小转向角（远处小编框） */
#define RP_AVOID_TURN_MAX_DEG  55.0f    /* 最大转向角（近处大目标） */
#define RP_AVOID_TURN_VD       0.04f    /* TURN 阶段缓慢前向速度 [m/s] */
#define RP_AVOID_PASS_MPS      0.15f    /* PASS 阶段前向速度 [m/s] */
#define RP_AVOID_VY_MPS        0.07f    /* 避障时侧向速度 [m/s]（朝自由侧滑开） */
#define RP_AVOID_PASS_MIN_MS   400u     /* PASS 至少保持时间，避免新帧未到就回拉 */
#define RP_AVOID_PASS_MAX_MS   3500u    /* PASS 最长保持（新帧不到也恢复朝目标） */
#define RP_AVOID_REARM_MS      500u     /* 机动结束后的重触发抑制时间 */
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
    float x;      /* 世界系 x [m]（起飞点前方为 +） */
    float y;      /* 世界系 y [m]（起飞点左侧为 +） */
} nav_wp_t;

typedef enum {
    RP_AV_IDLE = 0,
    RP_AV_TURN,      /* 朝自由侧转向 */
    RP_AV_PASS       /* 保持航向直行越过障碍 */
} rp_avoid_phase_t;

typedef struct {
    float vd;                 /* 纵向速度指令 [m/s]（机头前向） */
    float vy;                 /* 侧向速度指令 [m/s]（机体左正） */
    float yawrate_ccw_dps;    /* 偏航角速度指令 [deg/s]（逆时针为正） */
    float st;                 /* 平滑后的安全因子 */
    float vrep;               /* 平滑后的斥力速度 */
    float psi_r_deg;          /* 目标方位相对机头角 [deg]（左正） */
    float dist_m;             /* 到目标距离 [m] */
    bool  obstacle;           /* 有满足阈值且未过期的检测 */
    bool  critical;           /* 该障碍落入临界中心带 */
    bool  vision_ok;          /* 视觉流未超时（有新帧） */
    int   phase;              /* 避障阶段 rp_avoid_phase_t */
    int   side;               /* 避障方向：+1 左 / -1 右 / 0 无 */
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

/* 航线航点表（世界系，原点=起飞点，+x=上电朝向，+y=左）。
 * 6×6 场地、起飞点距近边 0.7m：场地范围 x∈[-0.7, 5.3], y∈[-3, 3]。
 *   WP1 (430,   0)：去程直飞 4.3m
 *   WP2 (430, 160)：左转横移 1.6m（贴近场地左后角，留 1.4m 余量）
 *   WP3 ( 60, 160)：返程 3.7m，到点悬停 1s 后自动降落（离近边 1.3m）
 * 总里程 ≈ 9.6m。要更长/更短直接改本表；改后确认航点在 NAV_SAFE_* 内（含 0.6m 余量）。 */
static const nav_wp_t s_route[] = {
  { 4.30f, 0.00f },
  { 4.30f, 1.60f },
  { 0.60f, 1.60f },
};
#define NAV_ROUTE_N  (sizeof(s_route) / sizeof(s_route[0]))

/* 任务状态机 */
static mission_state_t s_state = MS_TAKEOFF;
static uint32_t s_wp_idx = 0u;           /* 当前目标航点下标 */
static float s_hold_x = 0.0f;
static float s_hold_y = 0.0f;
static float s_hold_z = NAV_ALT_M;
static float s_hold_yaw = 0.0f;

/* 规划器低通状态 */
static float rp_safety = 1.0f;
static float rp_vrep = 0.0f;
static rp_out_t s_plan;

/* 反应式避障机动状态（短时锁存） */
static rp_avoid_phase_t rp_av_phase = RP_AV_IDLE;
static int      rp_av_side = 0;          /* +1 左 / -1 右 */
static float    rp_av_turn_deg = 30.0f;  /* 本次 TURN 目标转角 */
static float    rp_av_yaw0 = 0.0f;       /* TURN 起始航向 */
static float    rp_av_hold_yaw = 0.0f;   /* PASS 保持航向 */
static uint32_t rp_av_phase_ms = 0u;     /* 当前阶段开始时刻 */
static uint32_t rp_av_trigger_ts = 0u;   /* 触发机动的视觉帧时间戳 */
static uint32_t rp_av_done_ts = 0u;      /* 最近一次结束机动所依据的帧时间戳 */
static uint32_t rp_av_rearm_ms = 0u;     /* 重触发抑制截止时刻 */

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
  * @brief  任务入口：等控制使能 -> 起飞 -> 按航点表反应式避障巡线 -> 悬停降落。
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
  s_wp_idx = 0u;
  s_hold_x = 0.0f;
  s_hold_y = 0.0f;
  s_hold_z = NAV_ALT_M;
  s_hold_yaw = 0.0f;
  rp_reset();

  {
    float total = 0.0f, lx = 0.0f, ly = 0.0f;
    for (uint32_t i = 0u; i < (uint32_t)NAV_ROUTE_N; i++) {
      float ddx = s_route[i].x - lx, ddy = s_route[i].y - ly;
      total += sqrtf(ddx * ddx + ddy * ddy);
      lx = s_route[i].x;
      ly = s_route[i].y;
    }
    printf("[NAV] mission: route %u wp total=%dcm alt=%dcm vmax=%dcm/s kvel=%d/%d\r\n",
           (unsigned)NAV_ROUTE_N, (int)(total * 100.0f),
           (int)(NAV_ALT_M * 100.0f), (int)(RP_VMAX_MPS * 100.0f),
           (int)(RP_KVEL * 10.0f), 10);
  }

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
          const nav_wp_t *wp = &s_route[s_wp_idx];
          float ddx = wp->x - s_pose.x;
          float ddy = wp->y - s_pose.y;
          float dist = sqrtf(ddx * ddx + ddy * ddy);
          bool last = ((s_wp_idx + 1u) >= (uint32_t)NAV_ROUTE_N);
          float reach = last ? NAV_REACH_R_M : NAV_WP_R_M;

          if (dist < reach) {
            if (!last) {
              /* 中间航点：直接切下一个，不悬停、不把速度清零，同时复位规划器与避障锁存 */
              s_wp_idx++;
              rp_reset();
              have_plan = false;
              last_planner_ms = now - RP_PERIOD_MS;
              printf("[NAV] WP %lu/%u reached x=%d y=%d cm -> next (%d,%d)cm\r\n",
                     (unsigned long)s_wp_idx, (unsigned)NAV_ROUTE_N,
                     (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f),
                     (int)(s_route[s_wp_idx].x * 100.0f),
                     (int)(s_route[s_wp_idx].y * 100.0f));
            } else {
              s_hold_x = s_pose.x;
              s_hold_y = s_pose.y;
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
        }

        if ((now - last_planner_ms) >= RP_PERIOD_MS) {
          rp_step(s_pose.x, s_pose.y, s_pose.yaw,
                  s_route[s_wp_idx].x, s_route[s_wp_idx].y, &s_plan);
          last_planner_ms = now;
          have_plan = true;
        }

        if (have_plan) {
          /* 纵向速度=vd（vy=0），偏航角速度带符号下发 */
          demo_send_hover(s_plan.vd, s_plan.vy,
                          s_yaw_sign * s_plan.yawrate_ccw_dps, NAV_ALT_M);
        } else {
          demo_send_hover(0.0f, 0.0f, 0.0f, NAV_ALT_M);
        }

        if ((now - last_log_ms) >= NAV_LOG_PERIOD_MS) {
          last_log_ms = now;
          printf("[NAV] wp=%lu x=%d y=%d z=%d d=%dcm vd=%dcm/s vy=%dc w=%d St=%d vrep=%d "
                 "obs=%d(cl%d c%d cx%d w%d) crit=%d ph=%d side=%d vis=%d\r\n",
                 (unsigned long)s_wp_idx,
                 (int)(s_pose.x * 100.0f), (int)(s_pose.y * 100.0f),
                 (int)(s_pose.z * 100.0f),
                 (int)(s_plan.dist_m * 100.0f),
                 (int)(s_plan.vd * 100.0f),
                 (int)(s_plan.vy * 100.0f),
                 (int)(s_plan.yawrate_ccw_dps),
                 (int)(s_plan.st * 100.0f),
                 (int)(s_plan.vrep * 10.0f),
                 (int)s_plan.obstacle, s_plan.cls, s_plan.conf,
                 s_plan.cx, s_plan.w, (int)s_plan.critical,
                 s_plan.phase, s_plan.side, (int)s_plan.vision_ok);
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
  rp_av_phase = RP_AV_IDLE;
  rp_av_side = 0;
  rp_av_trigger_ts = 0u;
  rp_av_done_ts = 0u;
  rp_av_rearm_ms = 0u;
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
   * 单帧推理约 2s；若 ProcessTask/NPU 卡死，不能带着过期检测盲飞。 */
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
    out->vy = 0.0f;
    out->yawrate_ccw_dps = 0.0f;
    out->st = rp_safety;
    out->vrep = rp_vrep;
    out->psi_r_deg = 0.0f;
    out->dist_m = sqrtf(dx0 * dx0 + dy0 * dy0);
    out->obstacle = false;
    out->critical = false;
    out->vision_ok = false;
    out->phase = (int)rp_av_phase;
    out->side = rp_av_side;
    out->cls = 0;
    out->conf = 0;
    out->cx = 0;
    out->w = 0;
    return;
  }

  /* ---- 1) 取当前帧全部检测（conf>=0.5，按 conf 降序最多 RP_AVOID_DETS 个）----
   * 用全部检测而非只看 top-1：A) 多个障碍时按总占用选自由侧；
   * B) 防止 top-1 在远处小目标与近处大障碍间来回切换导致偏航抖动。 */
  od_pp_outBuffer_t dets[RP_AVOID_DETS];
  uint32_t det_ts = AI_GetLastFrameTick();
  uint32_t nd = AI_GetDetections(dets, RP_AVOID_DETS, RP_CONF_THRESH);
  bool det_valid = (nd > 0u) && ((now - det_ts) <= RP_DET_MAX_AGE_MS);
  bool frame_new = (det_ts != 0u) && (det_ts != rp_av_trigger_ts) &&
                   ((now - det_ts) <= RP_DET_MAX_AGE_MS);

  float coll_max = 0.0f;
  float left_occ = 0.0f;
  float right_occ = 0.0f;
  bool  blocked_in = false;    /* 障碍膨胀 BB 进入中心触发带 */
  bool  blocked_out = false;   /* 障碍膨胀 BB 仍在宽滞回走廊内 */
  bool  have_primary = false;
  od_pp_outBuffer_t primary = {0};

  if (det_valid) {
    for (uint32_t i = 0u; i < nd; i++) {
      od_pp_outBuffer_t d = dets[i];
      if (!(d.width > 0.0f)) {
        continue;
      }
      float halfw = d.width * 0.5f;
      float xmin_i = d.x_center - halfw - RP_MARGIN_NORM;
      float xmax_i = d.x_center + halfw + RP_MARGIN_NORM;

      bool in_band = (xmin_i <= (0.5f + RP_BAND_HALF)) && (xmax_i >= (0.5f - RP_BAND_HALF));
      bool in_hyst = (xmin_i <= (0.5f + RP_BAND_HALF_OUT)) && (xmax_i >= (0.5f - RP_BAND_HALF_OUT));
      if (!in_hyst) {
        continue;   /* 障碍已在画面两侧，不参与避障 */
      }
      blocked_out = true;
      if (!in_band) {
        continue;
      }
      blocked_in = true;

      /* 障碍膨胀 BB 落在左右半平面的宽度，用于选自由侧 */
      float lw = demo_minf(xmax_i, 0.5f) - xmin_i;
      float rw = xmax_i - demo_maxf(xmin_i, 0.5f);
      lw = demo_clampf(lw, 0.0f, 0.5f);
      rw = demo_clampf(rw, 0.0f, 0.5f);
      left_occ  = demo_clampf(left_occ + lw, 0.0f, 0.5f);
      right_occ = demo_clampf(right_occ + rw, 0.0f, 0.5f);

      /* 碰撞风险：宽度 20%W -> 0，80%W -> 1（取最宽的那个） */
      float c = (d.width - RP_W_MIN_NORM) / (RP_W_MAX_NORM - RP_W_MIN_NORM);
      c = demo_clampf(c, 0.0f, 1.0f);
      if (c > coll_max || !have_primary) {
        coll_max = c;
        primary = d;
        have_primary = true;
      }
    }
  }

  /* ---- 2) 安全因子与斥力（论文形式，多目标占用累加）---- */
  float st_raw = (coll_max - 1.0f) * (coll_max - 1.0f);   /* (collrisk - 1)^2 */
  rp_safety = RP_ALPHA * st_raw + (1.0f - RP_ALPHA) * rp_safety;

  float vrep_raw = 0.0f;
  if (det_valid && blocked_in) {
    /* 障碍占得少的一侧为自由侧：左少 -> 向左(+)，右少 -> 向右(-) */
    if (left_occ <= right_occ) {
      vrep_raw =  RP_KVEL * (left_occ  / 0.5f);
    } else {
      vrep_raw = -RP_KVEL * (right_occ / 0.5f);
    }
  }
  rp_vrep = RP_BETA * vrep_raw + (1.0f - RP_BETA) * rp_vrep;

  /* ---- 3) 目标方向相对机头角 psi_r 与距离 ---- */
  float dx = tx - px;
  float dy = ty - py;
  float dist = sqrtf(dx * dx + dy * dy);
  float psi_r = atan2f(dy, dx) - (pyaw_deg * RP_DEG2RAD);
  while (psi_r >  RP_PI_F) psi_r -= 2.0f * RP_PI_F;
  while (psi_r <= -RP_PI_F) psi_r += 2.0f * RP_PI_F;

  /* 朝向因子：1 - |psi_r|/180（0..1，机头正对目标=1，背对=0） */
  float hf = 1.0f - (fabsf(psi_r) * RP_RAD2DEG) / 180.0f;
  hf = demo_clampf(hf, 0.0f, 1.0f);

  /* 论文期望纵向速度 vd */
  float vd_goal = dist * rp_safety * hf;
  vd_goal = demo_clampf(vd_goal, 0.0f, RP_VMAX_MPS);

  /* ---- 4) 反应式避障状态机（IDLE -> TURN -> PASS -> IDLE）---- */
  float vd = vd_goal;
  float vy = 0.0f;
  float yawrate;

  if (rp_av_phase == RP_AV_IDLE) {
    bool rearm_ok = ((now - rp_av_rearm_ms) >= RP_AVOID_REARM_MS);
    bool new_vs_done = det_valid && (det_ts != rp_av_done_ts);
    if (blocked_in && det_valid && new_vs_done && rearm_ok) {
      /* 本章程启动：锁定自由侧（平局固定向左），转角随障碍宽度增大 */
      rp_av_side = (left_occ <= (right_occ + 0.02f)) ? 1 : -1;
      rp_av_turn_deg = demo_clampf(
          RP_AVOID_TURN_MIN_DEG +
              (RP_AVOID_TURN_MAX_DEG - RP_AVOID_TURN_MIN_DEG) * coll_max,
          RP_AVOID_TURN_MIN_DEG, RP_AVOID_TURN_MAX_DEG);
      rp_av_yaw0 = pyaw_deg;
      rp_av_trigger_ts = det_ts;
      rp_av_phase = RP_AV_TURN;
      rp_av_phase_ms = now;
      printf("[NAV] avoid start side=%d turn=%ddeg obs cl%d c%d cx%d w%d L%d R%d\r\n",
             rp_av_side, (int)rp_av_turn_deg,
             (int)primary.class_index, (int)(primary.conf * 100.0f),
             (int)(primary.x_center * 100.0f), (int)(primary.width * 100.0f),
             (int)(left_occ * 100.0f), (int)(right_occ * 100.0f));
    }
  }

  if (rp_av_phase == RP_AV_TURN) {
    /* 朝锁定侧转到 turn_deg（用罗盘航向判断转够；超时兜底防卡死） */
    float turned = demo_wrap180(pyaw_deg - rp_av_yaw0) * (float)rp_av_side;
    uint32_t turn_timeout = (uint32_t)(rp_av_turn_deg / RP_AVOID_TURN_DPS * 1000.0f * 1.25f + 200.0f);
    vd = RP_AVOID_TURN_VD;
    vy = (float)rp_av_side * RP_AVOID_VY_MPS * 0.5f;
    yawrate = (float)rp_av_side * RP_AVOID_TURN_DPS;
    if ((turned >= rp_av_turn_deg) || ((now - rp_av_phase_ms) >= turn_timeout)) {
      rp_av_phase = RP_AV_PASS;
      rp_av_phase_ms = now;
      rp_av_hold_yaw = pyaw_deg;   /* 转完后保持该航向直行 */
    }
  } else if (rp_av_phase == RP_AV_PASS) {
    /* 保持航向 + 继续朝自由侧微移，飞越障碍 */
    uint32_t el = now - rp_av_phase_ms;
    float yerr = demo_wrap180(rp_av_hold_yaw - pyaw_deg);
    yawrate = demo_clampf(1.5f * yerr, -15.0f, 15.0f);
    vd = RP_AVOID_PASS_MPS;
    vy = (float)rp_av_side * RP_AVOID_VY_MPS;

    if (frame_new && det_valid && blocked_out) {
      /* 新帧显示障碍仍在走廊里 */
      if (blocked_in && (el >= RP_AVOID_PASS_MIN_MS)) {
        /* 还没绕开：同侧补转 25° 再继续 */
        rp_av_turn_deg = 25.0f;
        rp_av_yaw0 = pyaw_deg;
        rp_av_phase = RP_AV_TURN;
        rp_av_phase_ms = now;
      }
    } else if ((el >= RP_AVOID_PASS_MIN_MS) &&
               ((frame_new && !blocked_out) || (el >= RP_AVOID_PASS_MAX_MS))) {
      /* 新帧确认障碍离开走廊，或超时：结束机动，恢复朝目标 */
      printf("[NAV] avoid done side=%d el=%lums clear=%d\r\n",
             rp_av_side, (unsigned long)el, (int)(frame_new && !blocked_out));
      rp_av_phase = RP_AV_IDLE;
      rp_av_done_ts = det_valid ? det_ts : rp_av_trigger_ts;
      rp_av_rearm_ms = now;
      rp_av_side = 0;
      /* 本拍按目标律输出 */
      {
        float psi_rep = atan2f(rp_vrep, vd_goal);
        yawrate = (psi_r * rp_safety + psi_rep) / RP_DT_S * RP_RAD2DEG;
        yawrate = demo_clampf(yawrate, -RP_YAW_RATE_MAX_DPS, RP_YAW_RATE_MAX_DPS);
        vd = vd_goal;
        vy = 0.0f;
      }
    }
  } else {
    /* IDLE：论文反应式律 */
    float psi_rep = atan2f(rp_vrep, vd_goal);
    yawrate = (psi_r * rp_safety + psi_rep) / RP_DT_S * RP_RAD2DEG;
    yawrate = demo_clampf(yawrate, -RP_YAW_RATE_MAX_DPS, RP_YAW_RATE_MAX_DPS);
  }

  /* ---- 5) 输出 ---- */
  out->vd = vd;
  out->vy = vy;
  out->yawrate_ccw_dps = yawrate;
  out->st = rp_safety;
  out->vrep = rp_vrep;
  out->psi_r_deg = psi_r * RP_RAD2DEG;
  out->dist_m = dist;
  out->obstacle = det_valid;
  out->critical = blocked_in || (rp_av_phase != RP_AV_IDLE);
  out->vision_ok = true;
  out->phase = (int)rp_av_phase;
  out->side = rp_av_side;
  if (det_valid && have_primary) {
    out->cls  = (int)primary.class_index;
    out->conf = (int)(primary.conf * 100.0f);
    out->cx   = (int)(primary.x_center * 100.0f);
    out->w    = (int)(primary.width * 100.0f);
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
  if ((s_pose.y < NAV_SAFE_Y_MIN_M) || (s_pose.y > NAV_SAFE_Y_MAX_M)) {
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
