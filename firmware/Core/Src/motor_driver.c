/**
 * =============================================================================
 * 仿生蝴蝶 - 四电机驱动代码（基于实际原理图 V3.5）
 * MCU: STM32G031G8U6
 * 驱动芯片: DRV8837 x4
 * 主控板: 创源启明 仿生蝴蝶四驱控制板 开源2.0
 * =============================================================================
 *
 * 引脚映射（来自原理图）：
 *
 *   Motor 1 (左下) - DRV8837 U71:
 *     PWM_M1_1 = PB3  -> TIM1_CH2  -> U71 IN1
 *     PWM_M1_2 = PB4  -> TIM3_CH1  -> U71 IN2
 *
 *   Motor 2 (右上) - DRV8837 U72:
 *     PWM_M2_1 = PA2  -> TIM2_CH3  -> U72 IN1
 *     PWM_M2_2 = PA3  -> TIM2_CH4  -> U72 IN2
 *
 *   Motor 3 (左上) - DRV8837 U73:
 *     PWM_M3_1 = PB0  -> TIM3_CH3  -> U73 IN1
 *     PWM_M3_2 = PB5  -> TIM3_CH2  -> U73 IN2
 *
 *   Motor 4 (右下) - DRV8837 U74:
 *     PWM_M4_1 = PB1  -> TIM3_CH4  -> U74 IN1
 *     PWM_M4_2 = PA8  -> TIM1_CH1  -> U74 IN2
 *
 * 翅膀分组：
 *   左翅膀 = M1(左下) + M3(左上)
 *   右翅膀 = M2(右上) + M4(右下)
 *
 * 定时器分配：
 *   TIM1: CH1(PA8), CH2(PB3)          -> PSC=63, ARR=999
 *   TIM2: CH3(PA2), CH4(PA3)          -> PSC=63, ARR=999
 *   TIM3: CH1(PB4), CH2(PB5), CH3(PB0), CH4(PB1) -> PSC=63, ARR=999
 *
 * CubeMX 配置：
 *   TIM1: Internal Clock, CH1 + CH2 PWM, PSC=63, ARR=999
 *   TIM2: Internal Clock, CH3 + CH4 PWM, PSC=63, ARR=999
 *   TIM3: Internal Clock, CH1 + CH2 + CH3 + CH4 PWM, PSC=63, ARR=999
 *   SYS: Serial Wire
 *   RCC: HCLK = 64MHz (HSI -> PLL)
 */

#include "main.h"
#include "motor_driver.h"
/* ======================== 外部变量（CubeMX 自动生成） ======================== */
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;

/* ======================== 宏定义 ======================== */
#define PWM_PERIOD  999

/* 每个电机的 IN1/IN2 映射表 */
typedef struct {
    TIM_HandleTypeDef *htim_in1;
    uint32_t           ch_in1;
    TIM_HandleTypeDef *htim_in2;
    uint32_t           ch_in2;
} MotorMap_t;

/* ======================== 电机映射表 ======================== */
static MotorMap_t motors[4];

static void Motor_InitMap(void)
{
    /* Motor 1 (左下): IN1=PB3(TIM1_CH2), IN2=PB4(TIM3_CH1) */
    motors[MOTOR1].htim_in1 = &htim1;  motors[MOTOR1].ch_in1 = TIM_CHANNEL_2;
    motors[MOTOR1].htim_in2 = &htim3;  motors[MOTOR1].ch_in2 = TIM_CHANNEL_1;

    /* Motor 2 (右上): IN1=PA2(TIM2_CH3), IN2=PA3(TIM2_CH4) */
    motors[MOTOR2].htim_in1 = &htim2;  motors[MOTOR2].ch_in1 = TIM_CHANNEL_3;
    motors[MOTOR2].htim_in2 = &htim2;  motors[MOTOR2].ch_in2 = TIM_CHANNEL_4;

/* Motor 3 (左上): IN1=PB5(TIM3_CH2), IN2=PB6(TIM1_CH3) */
motors[MOTOR3].htim_in1 = &htim3;  motors[MOTOR3].ch_in1 = TIM_CHANNEL_2;
motors[MOTOR3].htim_in2 = &htim1;  motors[MOTOR3].ch_in2 = TIM_CHANNEL_3;

    /* Motor 4 (右下): IN1=PB1(TIM3_CH4), IN2=PA8(TIM1_CH1) */
    motors[MOTOR4].htim_in1 = &htim3;  motors[MOTOR4].ch_in1 = TIM_CHANNEL_4;
    motors[MOTOR4].htim_in2 = &htim1;  motors[MOTOR4].ch_in2 = TIM_CHANNEL_1;
}

/* ======================== 单电机控制 ======================== */

/**
 * @brief  初始化所有电机 PWM 输出
 * @note   必须在 MX_TIM1/2/3_Init() 之后调用
 */
void Motor_Init(void)
{
    Motor_InitMap();

    /* TIM1: CH1(PA8) + CH2(PB3) */
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);

    /* TIM2: CH3(PA2) + CH4(PA3) */
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);

    /* TIM3: CH1(PB4) + CH2(PB5) + CH3(PB0) + CH4(PB1) */
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);

    /* 所有通道初始占空比 = 0 */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);
}

/**
 * @brief  设置单个电机的速度和方向
 * @param  motor: MOTOR1 / MOTOR2 / MOTOR3 / MOTOR4
 * @param  direction: DIR_FORWARD / DIR_REVERSE / DIR_BRAKE / DIR_COAST
 * @param  speed: 0~999
 */
void Motor_Set(uint8_t motor, uint8_t direction, uint16_t speed)
{
    if (motor > 3) return;
    if (speed > PWM_PERIOD) speed = PWM_PERIOD;

    MotorMap_t *m = &motors[motor];

    switch (direction) {
        case DIR_FORWARD:
            __HAL_TIM_SET_COMPARE(m->htim_in1, m->ch_in1, speed);
            __HAL_TIM_SET_COMPARE(m->htim_in2, m->ch_in2, 0);
            break;
        case DIR_REVERSE:
            __HAL_TIM_SET_COMPARE(m->htim_in1, m->ch_in1, 0);
            __HAL_TIM_SET_COMPARE(m->htim_in2, m->ch_in2, speed);
            break;
        case DIR_BRAKE:
            __HAL_TIM_SET_COMPARE(m->htim_in1, m->ch_in1, PWM_PERIOD);
            __HAL_TIM_SET_COMPARE(m->htim_in2, m->ch_in2, PWM_PERIOD);
            break;
        case DIR_COAST:
        default:
            __HAL_TIM_SET_COMPARE(m->htim_in1, m->ch_in1, 0);
            __HAL_TIM_SET_COMPARE(m->htim_in2, m->ch_in2, 0);
            break;
    }
}

void Motor_Stop(uint8_t motor)
{
    Motor_Set(motor, DIR_COAST, 0);
}

void Motor_StopAll(void)
{
    Motor_Stop(MOTOR1);
    Motor_Stop(MOTOR2);
    Motor_Stop(MOTOR3);
    Motor_Stop(MOTOR4);
}

/* ======================== 翅膀控制（四翼独立，带极性修正） ======================== */

/*
 * 电机极性表：+1 表示 DIR_FORWARD 对应"向下拍"，-1 表示需要反转
 *
 * 由于左右两侧电机为镜像安装，同样的 DIR_FORWARD 会使左右翅膀朝相反方向
 * 摆动。以下为预设值（左侧 +1，右侧 -1），**需要在样机上逐个验证**：
 *   1) 单独驱动一个电机（Motor_Set(Mx, DIR_FORWARD, 400); 延时看方向）
 *   2) 如果该翅膀是"向下拍"，保持 +1；如果"向上抬"，改为 -1
 */
static const int8_t motor_polarity[4] = {
    [MOTOR1] = +1,   /* 左下 */
    [MOTOR2] = -1,   /* 右上 (镜像) */
    [MOTOR3] = +1,   /* 左上 */
    [MOTOR4] = -1,   /* 右下 (镜像) */
};

static uint8_t Wing_ResolveDir(uint8_t wing, uint8_t logical_dir)
{
    if (wing > 3) return DIR_COAST;
    int8_t p = motor_polarity[wing];
    if (p < 0) {
        if (logical_dir == DIR_FORWARD) return DIR_REVERSE;
        if (logical_dir == DIR_REVERSE) return DIR_FORWARD;
    }
    return logical_dir;
}

void Wing_FlapDown(uint8_t wing, uint16_t speed)
{
    Motor_Set(wing, Wing_ResolveDir(wing, DIR_FORWARD), speed);
}

void Wing_FlapUp(uint8_t wing, uint16_t speed)
{
    Motor_Set(wing, Wing_ResolveDir(wing, DIR_REVERSE), speed);
}

void Wing_Stop(uint8_t wing)
{
    Motor_Set(wing, DIR_COAST, 0);
}

/* ======================== 四翅同步飞行控制 ======================== */

void Flap_AllDown(uint16_t speed)
{
    Wing_FlapDown(WING_LL, speed);
    Wing_FlapDown(WING_LU, speed);
    Wing_FlapDown(WING_RU, speed);
    Wing_FlapDown(WING_RL, speed);
}

void Flap_AllStop(void)
{
    Motor_StopAll();
}

/**
 * @brief  扑翅一次：四翅同时向下拍 + 停止回位
 */
void Fly_Flap(uint16_t speed, uint16_t down_ms, uint16_t up_ms)
{
    Flap_AllDown(speed);
    HAL_Delay(down_ms);
    Flap_AllStop();
    HAL_Delay(up_ms);
}

/**
 * @brief  直飞（四翅同步同速扑翅）
 */
void Fly_Straight(uint16_t speed, uint16_t duration_ms)
{
    uint16_t elapsed = 0;
    uint16_t flap_cycle = 350;

    while (elapsed < duration_ms) {
        Fly_Flap(speed, 150, 200);
        elapsed += flap_cycle;
    }
}

/**
 * @brief  左转（左侧两翅慢，右侧两翅快）
 */
void Fly_TurnLeft(uint16_t slow_speed, uint16_t fast_speed, uint16_t duration_ms)
{
    uint16_t elapsed = 0;
    uint16_t flap_cycle = 350;

    while (elapsed < duration_ms) {
        Wing_FlapDown(WING_LL, slow_speed);
        Wing_FlapDown(WING_LU, slow_speed);
        Wing_FlapDown(WING_RU, fast_speed);
        Wing_FlapDown(WING_RL, fast_speed);
        HAL_Delay(150);
        Flap_AllStop();
        HAL_Delay(200);
        elapsed += flap_cycle;
    }
}

/**
 * @brief  右转（左侧两翅快，右侧两翅慢）
 */
void Fly_TurnRight(uint16_t fast_speed, uint16_t slow_speed, uint16_t duration_ms)
{
    uint16_t elapsed = 0;
    uint16_t flap_cycle = 350;

    while (elapsed < duration_ms) {
        Wing_FlapDown(WING_LL, fast_speed);
        Wing_FlapDown(WING_LU, fast_speed);
        Wing_FlapDown(WING_RU, slow_speed);
        Wing_FlapDown(WING_RL, slow_speed);
        HAL_Delay(150);
        Flap_AllStop();
        HAL_Delay(200);
        elapsed += flap_cycle;
    }
}

/* ======================== 软启动 ======================== */

void Motor_SoftStart(uint8_t motor, uint8_t direction,
                     uint16_t target_speed, uint16_t ramp_time_ms)
{
    uint16_t steps = 50;
    uint16_t delay_per_step = ramp_time_ms / steps;

    for (uint16_t i = 1; i <= steps; i++) {
        uint16_t current_speed = (uint32_t)target_speed * i / steps;
        Motor_Set(motor, direction, current_speed);
        HAL_Delay(delay_per_step);
    }
}


/* ==========================================================================
 * main.c 示例
 * ========================================================================== */

#if 0  /* 改为 #if 1 编译运行 */

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM1_Init();
    MX_TIM2_Init();   /* 新增 */
    MX_TIM3_Init();

    /* USER CODE BEGIN 2 */

    Motor_Init();

    /* 上电自检：四个电机逐个低速转 1 秒 */
    Motor_Set(MOTOR1, DIR_FORWARD, 300);
    HAL_Delay(1000);
    Motor_Stop(MOTOR1);

    Motor_Set(MOTOR2, DIR_FORWARD, 300);
    HAL_Delay(1000);
    Motor_Stop(MOTOR2);

    Motor_Set(MOTOR3, DIR_FORWARD, 300);
    HAL_Delay(1000);
    Motor_Stop(MOTOR3);

    Motor_Set(MOTOR4, DIR_FORWARD, 300);
    HAL_Delay(1000);
    Motor_Stop(MOTOR4);

    HAL_Delay(500);

    /* USER CODE END 2 */

    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /*
         * ===== 差速转向来回飞示例 =====
         *
         * 直飞 3 秒 -> 左转 1 秒 -> 直飞 3 秒 -> 右转 1 秒
         * 循环形成来回飞行路径
         *
         * 参数说明：
         *   速度 700 = 70% 占空比（正常飞行）
         *   速度 400 = 40% 占空比（转弯时慢侧）
         *   可根据试飞效果调整
         */

        /* 直飞 3 秒 */
        Fly_Straight(700, 3000);

        /* 左转 1 秒（左翅慢400 右翅快700） */
        Fly_TurnLeft(400, 700, 1000);

        /* 直飞 3 秒 */
        Fly_Straight(700, 3000);

        /* 右转 1 秒（左翅快700 右翅慢400） */
        Fly_TurnRight(700, 400, 1000);

        /* USER CODE END WHILE */
    }
}

#endif
