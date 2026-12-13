/**
 ******************************************************************************
 * @file    bsp_encoder.h
 * @brief   编码器测速模块（TIM2/TIM3 编码器接口模式）
 *
 * 引脚分配：
 *   左电机编码器：PA0 = TIM2_CH1(A相), PA1 = TIM2_CH2(B相)
 *   右电机编码器：PA6 = TIM3_CH1(A相), PA7 = TIM3_CH2(B相)
 *
 * 编码器接口模式（Encoder Mode TI1/TI2）硬件正交计数，CPU 无需干预，
 * 只需周期读取计数值并清零。
 ******************************************************************************
 */
#ifndef __BSP_ENCODER_H
#define __BSP_ENCODER_H

#include "stdint.h"
#include "bsp_motor.h"

/**
 * @brief  初始化编码器定时器（TIM2/TIM3 编码器接口模式）
 */
void BSP_Encoder_Init(void);

/**
 * @brief  读取某电机编码器累计脉冲数并清零
 * @param  id    电机编号
 * @retval 一个采样周期内的脉冲计数（带符号，反映方向）
 */
int32_t BSP_Encoder_GetDelta(MotorId_t id);

/**
 * @brief  读取某电机编码器当前绝对计数值（不清零）
 * @param  id    电机编号
 * @retval 绝对计数值
 */
int32_t BSP_Encoder_GetCount(MotorId_t id);

/**
 * @brief  清零某电机编码器计数
 */
void BSP_Encoder_Clear(MotorId_t id);

#endif /* __BSP_ENCODER_H */
