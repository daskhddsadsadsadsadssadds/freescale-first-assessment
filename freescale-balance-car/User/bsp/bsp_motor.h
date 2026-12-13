/**
 ******************************************************************************
 * @file    bsp_motor.h
 * @brief   电机驱动模块（DRV8701E，PH/EN 控制接口）
 *
 * 控制逻辑（DRV8701E，尾缀 E = PH/EN 接口）：
 *   nSLEEP=1 时：
 *     EN=0       -> 刹车（慢衰减）
 *     EN=1, PH=0 -> 反转
 *     EN=1, PH=1 -> 正转
 *
 * PWM 打在 EN 引脚上实现调速（PH 只控制方向）。
 * 本工程约定：PWM 占空比 0~1000（对应 0.0%~100.0%）。
 ******************************************************************************
 */
#ifndef __BSP_MOTOR_H
#define __BSP_MOTOR_H

#include "stdint.h"

/* 电机编号 */
typedef enum
{
    MOTOR_LEFT  = 0,   /* 左电机 */
    MOTOR_RIGHT = 1,   /* 右电机 */
    MOTOR_NUM          /* 电机总数 */
} MotorId_t;

/* 方向定义 */
typedef enum
{
    MOTOR_FORWARD = 0, /* 前进/正转 */
    MOTOR_REVERSE = 1, /* 后退/反转 */
} MotorDir_t;

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化电机驱动（定时器 PWM + GPIO 方向/nSLEEP 引脚）
 * @note   需在 HAL 初始化完成后调用
 */
void BSP_Motor_Init(void);

/**
 * @brief  设置某电机输出（方向 + 占空比）
 * @param  id    电机编号（MOTOR_LEFT / MOTOR_RIGHT）
 * @param  dir   方向（MOTOR_FORWARD / MOTOR_REVERSE）
 * @param  duty  占空比 0~1000（0 = 全停，1000 = 全速）
 */
void BSP_Motor_Set(MotorId_t id, MotorDir_t dir, uint16_t duty);

/**
 * @brief  刹车（慢衰减制动，EN 拉低，PH 任意）
 * @param  id    电机编号
 */
void BSP_Motor_Brake(MotorId_t id);

/**
 * @brief  停止所有电机（两轮都刹车）
 */
void BSP_Motor_StopAll(void);

/**
 * @brief  使能/失能所有电机（nSLEEP 控制，倾倒保护时失能）
 * @param  enable 1=使能, 0=失能（彻底关断输出）
 */
void BSP_Motor_Enable(uint8_t enable);

#endif /* __BSP_MOTOR_H */
