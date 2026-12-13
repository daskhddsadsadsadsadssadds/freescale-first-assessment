/**
 ******************************************************************************
 * @file    bsp_imu.h
 * @brief   MPU6050 IMU 读取模块（硬件 I2C1，PB6=SCL, PB7=SDA）
 *
 * 提供加速度计、陀螺仪原始数据读取，以及三轴角度原始数据。
 * 姿态解算（互补滤波等）在 algorithm/filter 层完成，不在此模块。
 ******************************************************************************
 */
#ifndef __BSP_IMU_H
#define __BSP_IMU_H

#include "stdint.h"

/* 三轴原始数据结构 */
typedef struct
{
    int16_t ax, ay, az;   /* 加速度计原始值（LSB） */
    int16_t gx, gy, gz;   /* 陀螺仪原始值（LSB） */
    int16_t temp;         /* 温度原始值 */
} ImuRawData_t;

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化 MPU6050（I2C 外设 + 器件配置：量程、采样率、唤醒）
 * @retval 0=成功, 非0=失败（器件无应答）
 */
uint8_t BSP_IMU_Init(void);

/**
 * @brief  读取一组原始数据（加速度计 + 陀螺仪 + 温度）
 * @param  out  输出结构体指针
 * @retval 0=成功, 非0=失败
 */
uint8_t BSP_IMU_Read(ImuRawData_t *out);

/**
 * @brief  读取 WHO_AM_I 寄存器做自检
 * @retval 期望返回 0x68（MPU6050 默认地址下）
 */
uint8_t BSP_IMU_WhoAmI(void);

#endif /* __BSP_IMU_H */
