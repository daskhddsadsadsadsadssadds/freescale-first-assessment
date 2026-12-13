/**
 ******************************************************************************
 * @file    filter.c
 * @brief   互补滤波实现
 *
 * 融合公式：
 *   angle = alpha * (angle + gyro_rate * dt) + (1 - alpha) * acc_angle
 * 其中 gyro_rate 已减零偏。
 ******************************************************************************
 */
#include "filter.h"
#include "math.h"

/* MPU6050 灵敏度常量 */
#define ACCEL_LSB_PER_G   16384.0f   /* ±2g 量程：1g = 16384 LSB */
#define GYRO_LSB_PER_DPS  131.0f     /* ±250°/s 量程：1°/s = 131 LSB */

void Filter_Init(ComplFilter_t *f, float dt, float alpha)
{
    f->angle = 0.0f;
    f->gyro_rate = 0.0f;
    f->acc_angle = 0.0f;
    f->alpha = alpha;
    f->dt = dt;
    f->gyro_bias = 0.0f;

    /* TODO: 上电静止时采集若干次陀螺仪数据求均值，作为零偏 gyro_bias */
}

void Filter_Update(ComplFilter_t *f, float gyro_rate, float acc_angle)
{
    /* 减零偏 */
    float gyro = gyro_rate - f->gyro_bias;

    f->acc_angle = acc_angle;
    f->gyro_rate = gyro;

    /* 互补融合 */
    f->angle = f->alpha * (f->angle + gyro * f->dt)
             + (1.0f - f->alpha) * acc_angle;
}

/**
 * @brief  加速度计反算 pitch 倾角
 * @note   MPU6050 竖着立板安装：重力主轴落在 X 轴（ax 近似 +1g），
 *         az 近似 0。倾角绕 Y 轴（前进方向）变化，故用 atan2(az, ax)。
 *         车体竖直时 angle≈0，前倾时 az 增大 → angle>0。
 */
float Filter_AccAngle(int16_t ax, int16_t ay, int16_t az)
{
    (void)ay;
    return atan2f((float)az, (float)ax) * 180.0f / (float)M_PI;
}

float Filter_GyroRate(int16_t gyro_raw, float gyro_lsb_per_dps)
{
    return (float)gyro_raw / gyro_lsb_per_dps;
}
