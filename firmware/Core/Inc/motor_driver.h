/**
 * motor_driver.h - 仿生蝴蝶四电机驱动头文件
 * 四翼独立版本：一个电机 = 一个翅膀
 *   M1 = WING_LL (左下)   M3 = WING_LU (左上)
 *   M2 = WING_RU (右上)   M4 = WING_RL (右下)
 *
 * 注意：左右电机为镜像安装，故左右极性相反，见 motor_driver.c 的 motor_polarity[]
 */

#ifndef __MOTOR_DRIVER_H
#define __MOTOR_DRIVER_H

#include "main.h"

/* 单个电机编号 */
#define MOTOR1  0   /* 左下 - U71 */
#define MOTOR2  1   /* 右上 - U72 */
#define MOTOR3  2   /* 左上 - U73 */
#define MOTOR4  3   /* 右下 - U74 */

/* 翅膀编号（一个电机一个翅膀，与 MOTORx 同值，便于阅读） */
#define WING_LL  MOTOR1   /* 左下翅 */
#define WING_RU  MOTOR2   /* 右上翅 */
#define WING_LU  MOTOR3   /* 左上翅 */
#define WING_RL  MOTOR4   /* 右下翅 */

/* 方向 */
#define DIR_FORWARD  0
#define DIR_REVERSE  1
#define DIR_BRAKE    2
#define DIR_COAST    3

/* 单电机控制（底层，不带极性） */
void Motor_Init(void);
void Motor_Set(uint8_t motor, uint8_t direction, uint16_t speed);
void Motor_Stop(uint8_t motor);
void Motor_StopAll(void);

/* 翅膀控制（带极性修正，自动处理左右镜像） */
void Wing_FlapDown(uint8_t wing, uint16_t speed);  /* 向下拍（动力冲程） */
void Wing_FlapUp(uint8_t wing, uint16_t speed);    /* 向上回（通常不使用，靠弹性回位） */
void Wing_Stop(uint8_t wing);

/* 四翅同步飞行控制 */
void Flap_AllDown(uint16_t speed);     /* 四翅同时向下拍 */
void Flap_AllStop(void);
void Fly_Flap(uint16_t speed, uint16_t down_ms, uint16_t up_ms);        /* 直飞一次扑翅 */
void Fly_Straight(uint16_t speed, uint16_t duration_ms);
void Fly_TurnLeft(uint16_t slow_speed, uint16_t fast_speed, uint16_t duration_ms);
void Fly_TurnRight(uint16_t fast_speed, uint16_t slow_speed, uint16_t duration_ms);

/* 软启动 */
void Motor_SoftStart(uint8_t motor, uint8_t direction,
                     uint16_t target_speed, uint16_t ramp_time_ms);

#endif /* __MOTOR_DRIVER_H */
