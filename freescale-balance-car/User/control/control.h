/**
 ******************************************************************************
 * @file    control.h
 * @brief   主控制逻辑（定时任务调度 + 直立环/速度环串级控制 + 倾倒保护）
 *
 * 控制流程（每 5ms 由 TIM4 中断触发一次）：
 *   1. 读 IMU 原始数据
 *   2. 互补滤波求倾角 angle 与角速度 gyro_rate
 *   3. 读编码器求车速 speed
 *   4. 直立环 PD -> 角度控制量
 *   5. 速度环 PI -> 速度控制量
 *   6. 合成 PWM 输出给左右电机
 *   7. 判断是否倾倒，倾倒则停电机
 ******************************************************************************
 */
#ifndef __CONTROL_H
#define __CONTROL_H

#include "stdint.h"
#include "pid.h"
#include "filter.h"

/* 控制状态机 */
typedef enum
{
    CTRL_STOP = 0,      /* 停止（倾倒/未启动） */
    CTRL_BALANCE,       /* 自平衡运行 */
} CtrlState_t;

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化控制模块（PID 参数、滤波器、编码器、电机、IMU）
 */
void Control_Init(void);

/**
 * @brief  控制周期回调（由 TIM4 中断服务函数调用，5ms 一次）
 * @note   在 HAL_TIM_PeriodElapsedCallback 里对 TIM4 调用本函数
 */
void Control_Task(void);

/**
 * @brief  获取当前倾角（度，调试/上位机用）
 */
float Control_GetAngle(void);

/**
 * @brief  获取当前角速度（度/秒，调试用）
 */
float Control_GetGyroRate(void);

/**
 * @brief  获取当前车速（编码器脉冲/周期，调试用）
 */
float Control_GetSpeed(void);

/**
 * @brief  获取当前控制状态
 */
CtrlState_t Control_GetState(void);

/**
 * @brief  启动/停止平衡（手动控制入口）
 * @param  start 1=启动平衡, 0=停止
 */
void Control_Start(uint8_t start);

#endif /* __CONTROL_H */
