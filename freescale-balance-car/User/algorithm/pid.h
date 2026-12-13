/**
 ******************************************************************************
 * @file    pid.h
 * @brief   PID 控制器（直立环 + 速度环，位置式）
 *
 * 位置式 PID 公式：
 *   u(t) = Kp*e(t) + Ki*Σe(t)*dt + Kd*(e(t)-e(t-1))/dt
 *
 * 自平衡小车控制结构：
 *   直立环（角度环，PD）：Kp_angle * angle + Kd_angle * gyro_rate
 *   速度环（PI）：        Kp_speed * speed_err + Ki_speed * Σspeed_err
 *   最终输出 = 直立环输出 - 速度环输出（速度环与直立环符号相反）
 ******************************************************************************
 */
#ifndef __PID_H
#define __PID_H

#include "stdint.h"

/* PID 参数结构（位置式，带输出限幅与积分限幅） */
typedef struct
{
    float kp, ki, kd;      /* 比例/积分/微分系数 */
    float integral;        /* 积分累加 */
    float integral_limit;  /* 积分限幅（抗积分饱和） */
    float out_limit;       /* 输出限幅 */
    float last_error;      /* 上次误差 */
} Pid_t;

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化 PID 控制器
 * @param  pid   控制器结构指针
 * @param  kp,ki,kd  三系数
 * @param  out_limit  输出限幅（绝对值）
 * @param  integral_limit 积分限幅（绝对值）
 */
void PID_Init(Pid_t *pid, float kp, float ki, float kd,
              float out_limit, float integral_limit);

/**
 * @brief  单步计算 PID 输出（位置式）
 * @param  pid       控制器结构指针
 * @param  target    目标值
 * @param  feedback  反馈值
 * @param  dt        采样周期（秒）
 * @retval 控制输出（已限幅）
 */
float PID_Calc(Pid_t *pid, float target, float feedback, float dt);

/**
 * @brief  清零 PID 状态（积分、上次误差）
 */
void PID_Reset(Pid_t *pid);

#endif /* __PID_H */
