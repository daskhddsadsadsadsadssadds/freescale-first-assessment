/**
 ******************************************************************************
 * @file    pid.c
 * @brief   PID 控制器实现（位置式，带积分/输出限幅）
 ******************************************************************************
 */
#include "pid.h"

void PID_Init(Pid_t *pid, float kp, float ki, float kd,
              float out_limit, float integral_limit)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0.0f;
    pid->integral_limit = integral_limit;
    pid->out_limit = out_limit;
    pid->last_error = 0.0f;
}

float PID_Calc(Pid_t *pid, float target, float feedback, float dt)
{
    float error = target - feedback;

    /* 比例 */
    float p_out = pid->kp * error;

    /* 积分（带限幅，抗积分饱和） */
    pid->integral += error * dt;
    if (pid->integral > pid->integral_limit)
        pid->integral = pid->integral_limit;
    else if (pid->integral < -pid->integral_limit)
        pid->integral = -pid->integral_limit;
    float i_out = pid->ki * pid->integral;

    /* 微分（用误差差分，避免对噪声敏感；若用陀螺仪角速度可直接作微分项） */
    float d_out = (dt > 1e-6f) ? pid->kd * (error - pid->last_error) / dt : 0.0f;
    pid->last_error = error;

    /* 合成并限幅 */
    float out = p_out + i_out + d_out;
    if (out > pid->out_limit)       out = pid->out_limit;
    else if (out < -pid->out_limit) out = -pid->out_limit;

    return out;
}

void PID_Reset(Pid_t *pid)
{
    pid->integral = 0.0f;
    pid->last_error = 0.0f;
}
