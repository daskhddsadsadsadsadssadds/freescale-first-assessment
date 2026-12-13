/**
 ******************************************************************************
 * @file    filter.h
 * @brief   姿态解算——互补滤波（预留卡尔曼接口）
 *
 * 原理：
 *   倾角 = 陀螺仪积分（短期准，长期漂移）
 *        + 加速度计反算（长期准，短期受振动干扰）
 *   互补滤波 = α * 陀螺仪积分 + (1-α) * 加速度计角度
 *   通过高通滤陀螺仪漂移、低通滤加速度计噪声。
 *
 * 本文件实现角度（angle）与角速度（gyro）的融合输出。
 * 预留接口便于后续替换为卡尔曼滤波（kalman.c/h）。
 ******************************************************************************
 */
#ifndef __FILTER_H
#define __FILTER_H

#include "stdint.h"

/* 互补滤波参数结构 */
typedef struct
{
    float angle;      /* 融合后的倾角（度） */
    float gyro_rate;  /* 滤波后的角速度（度/秒） */
    float acc_angle;  /* 加速度计单独反算的角度（度，调试用） */
    float alpha;      /* 互补系数（0~1），越大越信陀螺仪，典型 0.98 */
    float dt;         /* 采样周期（秒），典型 0.005（200Hz） */
    float gyro_bias;  /* 陀螺仪零偏（度/秒，上电校准） */
} ComplFilter_t;

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化互补滤波器（含陀螺仪零偏校准）
 * @param  f    滤波器结构指针
 * @param  dt   采样周期（秒）
 * @param  alpha 互补系数
 */
void Filter_Init(ComplFilter_t *f, float dt, float alpha);

/**
 * @brief  单步更新姿态
 * @param  f         滤波器结构指针
 * @param  gyro_rate 陀螺仪角速度（度/秒，已减零偏）
 * @param  acc_angle 加速度计反算角度（度）
 */
void Filter_Update(ComplFilter_t *f, float gyro_rate, float acc_angle);

/**
 * @brief  由加速度计三轴原始值反算倾角（绕俯仰轴 pitch）
 * @param  ax,ay,az  加速度计原始值（LSB）
 * @retval 倾角（度）
 */
float Filter_AccAngle(int16_t ax, int16_t ay, int16_t az);

/**
 * @brief  由陀螺仪原始值换算角速度（度/秒）
 * @param  gyro_raw 陀螺仪原始值（LSB）
 * @param  gyro_lsb_per_dps  陀螺仪灵敏度（LSB/(度/秒)），如 ±250 时为 131
 * @retval 角速度（度/秒）
 */
float Filter_GyroRate(int16_t gyro_raw, float gyro_lsb_per_dps);

#endif /* __FILTER_H */
