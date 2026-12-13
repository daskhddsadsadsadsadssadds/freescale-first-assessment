/**
 ******************************************************************************
 * @file    control.c
 * @brief   主控制逻辑（串级控制 + 倾倒保护）
 *
 * 控制周期：5ms（TIM4 中断）
 * 结构：直立环（PD）串 速度环（PI），最终输出 PWM。
 *
 * 注：本文件为框架，具体 PID 参数需在调参阶段整定（见学习笔记 09-PID 控制）。
 ******************************************************************************
 */
#include "control.h"
#include "bsp_motor.h"
#include "bsp_encoder.h"
#include "bsp_imu.h"
#include "bsp_uart.h"

/* 控制周期（秒） */
#define CTRL_DT      0.005f

/* 倾倒保护阈值（度），超过则停电机 */
#define TILT_LIMIT   45.0f

/* 速度目标（暂定 0 = 原地平衡） */
#define SPEED_TARGET 0.0f

/* 调试发送开关 */
#define DEBUG_UART_EN  1

/* 模块内状态 */
static ComplFilter_t g_filter;   /* 互补滤波器 */
static Pid_t g_pid_angle;        /* 直立环（PD，用角度+角速度） */
static Pid_t g_pid_speed;        /* 速度环（PI，用速度误差） */
static CtrlState_t g_state = CTRL_STOP;

static float g_angle = 0.0f;      /* 当前倾角 */
static float g_gyro_rate = 0.0f;  /* 当前角速度 */
static float g_speed = 0.0f;      /* 当前车速 */
static int32_t g_enc_sum = 0;     /* 编码器累计（速度环积分用） */

void Control_Init(void)
{
    /* 外设初始化 */
    BSP_IMU_Init();
    BSP_Encoder_Init();
    BSP_Motor_Init();
    BSP_UART_Init();

    /* 滤波器：200Hz，互补系数 0.98 */
    Filter_Init(&g_filter, CTRL_DT, 0.98f);

    /* 直立环：PD，系数待整定 */
    PID_Init(&g_pid_angle, 0.0f, 0.0f, 0.0f, 1000.0f, 0.0f);

    /* 速度环：PI，系数待整定 */
    PID_Init(&g_pid_speed, 0.0f, 0.0f, 0.0f, 300.0f, 200.0f);

    g_state = CTRL_STOP;
}

void Control_Task(void)
{
    /* 1. 读 IMU */
    ImuRawData_t imu;
    if (BSP_IMU_Read(&imu) != 0)
    {
        return; /* 读失败，本周期跳过 */
    }

    /* 2. 互补滤波求姿态 */
    float gyro = Filter_GyroRate(imu.gy, 131.0f);        /* 绕俯仰轴的角速度 */
    float acc_angle = Filter_AccAngle(imu.ax, imu.ay, imu.az);
    Filter_Update(&g_filter, gyro, acc_angle);
    g_angle = g_filter.angle;
    g_gyro_rate = g_filter.gyro_rate;

    /* 3. 倾倒保护：超过阈值直接停电机 */
    if (g_angle > TILT_LIMIT || g_angle < -TILT_LIMIT)
    {
        BSP_Motor_StopAll();
        BSP_Motor_Enable(0);
        g_state = CTRL_STOP;
        return;
    }

    if (g_state != CTRL_BALANCE)
    {
        return;
    }

    /* 4. 读编码器求车速（累加脉冲） */
    int32_t dl = BSP_Encoder_GetDelta(MOTOR_LEFT);
    int32_t dr = BSP_Encoder_GetDelta(MOTOR_RIGHT);
    g_enc_sum += (dl + dr) / 2;
    g_speed = (float)g_enc_sum;

    /* 5. 直立环：PD（角度 + 角速度微分项） */
    /* 直立环输出 = Kp*angle + Kd*gyro_rate */
    float balance_out = g_pid_angle.kp * g_angle + g_pid_angle.kd * g_gyro_rate;

    /* 6. 速度环：PI */
    float speed_out = PID_Calc(&g_pid_speed, SPEED_TARGET, g_speed, CTRL_DT);

    /* 7. 合成输出（速度环与直立环符号相反） */
    float out = balance_out - speed_out;

    /* 8. 输出 PWM（左右轮同向，差速项可在此扩展） */
    uint16_t duty = (uint16_t)(out > 0 ? out : -out);
    if (duty > 1000) duty = 1000;
    MotorDir_t dir = (out >= 0) ? MOTOR_FORWARD : MOTOR_REVERSE;

    BSP_Motor_Set(MOTOR_LEFT,  dir, duty);
    BSP_Motor_Set(MOTOR_RIGHT, dir, duty);

    /* 9. 调试输出（VOFA+） */
    if (DEBUG_UART_EN)
    {
        float dbg[4] = { g_angle, g_gyro_rate, g_speed, out };
        BSP_UART_SendFloatVofa(dbg, 4);
    }
}

float Control_GetAngle(void)    { return g_angle; }
float Control_GetGyroRate(void) { return g_gyro_rate; }
float Control_GetSpeed(void)    { return g_speed; }
CtrlState_t Control_GetState(void) { return g_state; }

void Control_Start(uint8_t start)
{
    if (start)
    {
        PID_Reset(&g_pid_speed);
        g_enc_sum = 0;
        BSP_Motor_Enable(1);
        g_state = CTRL_BALANCE;
    }
    else
    {
        BSP_Motor_StopAll();
        BSP_Motor_Enable(0);
        g_state = CTRL_STOP;
    }
}
