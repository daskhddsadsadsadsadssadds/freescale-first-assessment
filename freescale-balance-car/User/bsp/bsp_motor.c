/**
 ******************************************************************************
 * @file    bsp_motor.c
 * @brief   电机驱动实现（DRV8701E，PH/EN 接口）
 *
 * 引脚（见 02-STM32引脚分配.md，网络名对齐原理图实际命名）：
 *   左电机 L-EN(PWM)  = PA8  = TIM1_CH1
 *   右电机 R-EN(PWM)  = PA11 = TIM1_CH4
 *   左电机 L-DIR(方向) = PB0
 *   右电机 R-DIR(方向) = PB1
 *   NSLEEP(使能，两路共用) = PB8
 *
 * 说明：本文件是驱动框架，PWM 定时器（TIM1）与 GPIO 的具体 HAL 初始化
 *       在 Core/Src/tim.c 与 gpio.c（CubeMX 生成）中完成，这里只做控制逻辑。
 ******************************************************************************
 */
#include "bsp_motor.h"

/* TODO: 取消注释，在 CubeMX 生成 main.h 后启用 */
/* #include "main.h" */

/* 占空比满量程（对应 PWM 周期计数值，由 CubeMX 配置的 ARR 决定，这里用 1000 归一化） */
#define MOTOR_DUTY_MAX   1000U

/* 方向引脚电平映射（DRV8701E：PH=1 正转, PH=0 反转） */
#define PH_FORWARD_LEVEL  GPIO_PIN_SET
#define PH_REVERSE_LEVEL  GPIO_PIN_RESET

/**
 * @brief  初始化电机驱动
 * @note   GPIO 初始化在 CubeMX 生成的 gpio.c 完成，此处仅做逻辑态初始化
 */
void BSP_Motor_Init(void)
{
    /* 上电默认：失能（nSLEEP 拉低），PWM 输出 0，方向置正转 */
    BSP_Motor_Enable(0);
    BSP_Motor_StopAll();
}

/**
 * @brief  设置某电机输出
 */
void BSP_Motor_Set(MotorId_t id, MotorDir_t dir, uint16_t duty)
{
    if (id >= MOTOR_NUM)
    {
        return;
    }

    /* 限幅 */
    if (duty > MOTOR_DUTY_MAX)
    {
        duty = MOTOR_DUTY_MAX;
    }

    /* 方向引脚（L-DIR / R-DIR） */
    if (id == MOTOR_LEFT)
    {
        /* TODO: HAL_GPIO_WritePin(L_DIR_GPIO_Port, L_DIR_Pin,
                 dir == MOTOR_FORWARD ? PH_FORWARD_LEVEL : PH_REVERSE_LEVEL); */
        /* TODO: 设置左电机 PWM 占空比 TIM1_CH1，值 = duty */
    }
    else
    {
        /* TODO: HAL_GPIO_WritePin(R_DIR_GPIO_Port, R_DIR_Pin,
                 dir == MOTOR_FORWARD ? PH_FORWARD_LEVEL : PH_REVERSE_LEVEL); */
        /* TODO: 设置右电机 PWM 占空比 TIM1_CH4 */
    }
    (void)dir;
}

/**
 * @brief  刹车（EN 拉低 => PWM 占空比 0，PH 保持）
 */
void BSP_Motor_Brake(MotorId_t id)
{
    BSP_Motor_Set(id, MOTOR_FORWARD, 0);
}

/**
 * @brief  停止所有电机
 */
void BSP_Motor_StopAll(void)
{
    BSP_Motor_Brake(MOTOR_LEFT);
    BSP_Motor_Brake(MOTOR_RIGHT);
}

/**
 * @brief  使能/失能（NSLEEP 控制，两路共用一个引脚）
 */
void BSP_Motor_Enable(uint8_t enable)
{
    /* NSLEEP 高有效：enable=1 拉高，enable=0 拉低（彻底关断），两路共用一个引脚 */
    /* TODO: HAL_GPIO_WritePin(NSLEEP_GPIO_Port, NSLEEP_Pin,
             enable ? GPIO_PIN_SET : GPIO_PIN_RESET); */
    (void)enable;
}
