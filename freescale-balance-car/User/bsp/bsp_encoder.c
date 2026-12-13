/**
 ******************************************************************************
 * @file    bsp_encoder.c
 * @brief   编码器测速实现（TIM2/TIM3 编码器接口模式）
 *
 * 引脚：PA0/PA1 = TIM2（左），PA6/PA7 = TIM3（右）
 * 定时器配置（CubeMX 生成 tim.c）：
 *   - Combined Channels = Encoder Mode
 *   - Counter Period = 65535（16bit 自动重载，用 int16 读差值）
 *   - Encoder Mode = TI1 and TI2（4 倍频）
 ******************************************************************************
 */
#include "bsp_encoder.h"

/* TODO: 取消注释
#include "main.h"
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
*/

void BSP_Encoder_Init(void)
{
    /* 启动编码器定时器（CubeMX 若未在 main 启动，则此处启动） */
    /* TODO: HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL); */
    /* TODO: HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL); */

    BSP_Encoder_Clear(MOTOR_LEFT);
    BSP_Encoder_Clear(MOTOR_RIGHT);
}

/**
 * @brief  读取编码器绝对计数值
 * @note   TIMx->CNT 在编码器模式下为 16bit，用 int16_t 读可得到带符号值
 */
int32_t BSP_Encoder_GetCount(MotorId_t id)
{
    if (id == MOTOR_LEFT)
    {
        /* TODO: return (int16_t)__HAL_TIM_GET_COUNTER(&htim2); */
        return 0;
    }
    else
    {
        /* TODO: return (int16_t)__HAL_TIM_GET_COUNTER(&htim3); */
        return 0;
    }
}

/**
 * @brief  读取一个周期内的增量（读后清零）
 */
int32_t BSP_Encoder_GetDelta(MotorId_t id)
{
    int32_t delta = BSP_Encoder_GetCount(id);
    BSP_Encoder_Clear(id);
    return delta;
}

/**
 * @brief  清零计数
 */
void BSP_Encoder_Clear(MotorId_t id)
{
    if (id == MOTOR_LEFT)
    {
        /* TODO: __HAL_TIM_SET_COUNTER(&htim2, 0); */
    }
    else
    {
        /* TODO: __HAL_TIM_SET_COUNTER(&htim3, 0); */
    }
}
