/**
 ******************************************************************************
 * @file    bsp_imu.c
 * @brief   MPU6050 读取实现（硬件 I2C1，PB6=SCL, PB7=SDA）
 *
 * 关键寄存器（MPU6050，器件地址 0x68 << 1 = 0xD0）：
 *   PWR_MGMT_1  = 0x6B  (复位后写 0x00 唤醒)
 *   SMPLRT_DIV  = 0x19  (采样率分频)
 *   CONFIG      = 0x1A  (DLPF 低通滤波)
 *   GYRO_CONFIG = 0x1B  (陀螺仪量程)
 *   ACCEL_CONFIG= 0x1C  (加速度计量程)
 *   ACCEL_XOUT_H= 0x3B  (加速度计数据起始地址)
 *   GYRO_XOUT_H = 0x43  (陀螺仪数据起始地址)
 *   WHO_AM_I    = 0x75  (期望返回 0x68)
 ******************************************************************************
 */
#include "bsp_imu.h"

#include "main.h"
extern I2C_HandleTypeDef hi2c1;

/* MPU6050 器件地址（7bit 0x68，左移 1 位） */
#define MPU6050_ADDR     (0x68 << 1)

/* 寄存器地址 */
#define MPU_REG_WHO_AM_I      0x75
#define MPU_REG_PWR_MGMT_1    0x6B
#define MPU_REG_SMPLRT_DIV    0x19
#define MPU_REG_CONFIG        0x1A
#define MPU_REG_GYRO_CONFIG   0x1B
#define MPU_REG_ACCEL_CONFIG  0x1C
#define MPU_REG_ACCEL_XOUT_H  0x3B
#define MPU_REG_GYRO_XOUT_H   0x43

/* 内部：写单寄存器 */
static uint8_t IMU_WriteReg(uint8_t reg, uint8_t val)
{
    uint8_t buf[2] = {reg, val};
    if (HAL_I2C_Master_Transmit(&hi2c1, MPU6050_ADDR, buf, 2, 100) != HAL_OK)
        return 1;
    return 0;
}

/* 内部：读多字节 */
static uint8_t IMU_ReadRegs(uint8_t reg, uint8_t *buf, uint8_t len)
{
    if (HAL_I2C_Master_Transmit(&hi2c1, MPU6050_ADDR, &reg, 1, 100) != HAL_OK)
        return 1;
    if (HAL_I2C_Master_Receive(&hi2c1, MPU6050_ADDR, buf, len, 100) != HAL_OK)
        return 1;
    return 0;
}

uint8_t BSP_IMU_Init(void)
{
    /* 1. 唤醒：PWR_MGMT_1 写 0x00（退出睡眠，时钟选内部 8MHz） */
    IMU_WriteReg(MPU_REG_PWR_MGMT_1, 0x00);

    /* 2. 采样率：SMPLRT_DIV = 0（1kHz / (1+0) = 1kHz） */
    IMU_WriteReg(MPU_REG_SMPLRT_DIV, 0x00);

    /* 3. DLPF：CONFIG = 0x03（低通 44Hz，减小噪声） */
    IMU_WriteReg(MPU_REG_CONFIG, 0x03);

    /* 4. 陀螺仪量程：±250°/s（GYRO_CONFIG = 0x00） */
    IMU_WriteReg(MPU_REG_GYRO_CONFIG, 0x00);

    /* 5. 加速度计量程：±2g（ACCEL_CONFIG = 0x00） */
    IMU_WriteReg(MPU_REG_ACCEL_CONFIG, 0x00);

    /* 自检 */
    return (BSP_IMU_WhoAmI() == 0x68) ? 0 : 1;
}

uint8_t BSP_IMU_Read(ImuRawData_t *out)
{
    uint8_t buf[14];
    if (IMU_ReadRegs(MPU_REG_ACCEL_XOUT_H, buf, 14) != 0)
    {
        return 1;
    }

    /* 大端拼接 */
    out->ax  = (int16_t)((buf[0]  << 8) | buf[1]);
    out->ay  = (int16_t)((buf[2]  << 8) | buf[3]);
    out->az  = (int16_t)((buf[4]  << 8) | buf[5]);
    out->temp= (int16_t)((buf[6]  << 8) | buf[7]);
    out->gx  = (int16_t)((buf[8]  << 8) | buf[9]);
    out->gy  = (int16_t)((buf[10] << 8) | buf[11]);
    out->gz  = (int16_t)((buf[12] << 8) | buf[13]);

    return 0;
}

uint8_t BSP_IMU_WhoAmI(void)
{
    uint8_t id = 0;
    IMU_ReadRegs(MPU_REG_WHO_AM_I, &id, 1);
    return id;
}
