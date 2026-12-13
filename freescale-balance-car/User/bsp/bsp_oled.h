/**
 ******************************************************************************
 * @file    bsp_oled.h
 * @brief   0.96 寸 OLED SSD1306 显示模块（I2C1，与 MPU6050 共用 PB6=SCL, PB7=SDA）
 *
 * 器件地址：0x3C << 1 = 0x78（7bit 地址 0x3C）
 * 分辨率：128 x 64
 * 与 MPU6050（0x68）共用 I2C1 总线，地址不同不冲突。
 ******************************************************************************
 */
#ifndef __BSP_OLED_H
#define __BSP_OLED_H

#include "stdint.h"

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化 OLED（SSD1306 初始化序列 + 清屏）
 * @retval 0=成功, 非0=失败
 */
uint8_t BSP_OLED_Init(void);

/**
 * @brief  清屏（全灭）
 */
void BSP_OLED_Clear(void);

/**
 * @brief  整屏刷新（更新显示缓冲）
 */
void BSP_OLED_Refresh(void);

/**
 * @brief  在指定位置显示一个 ASCII 字符
 * @param  x  列（0~127）
 * @param  y  行（0~7，每行 8 像素高）
 * @param  ch ASCII 字符
 */
void BSP_OLED_ShowChar(uint8_t x, uint8_t y, uint8_t ch);

/**
 * @brief  在指定位置显示字符串
 * @param  x  起始列
 * @param  y  行（0~7）
 * @param  str 以 '\0' 结尾的字符串
 */
void BSP_OLED_ShowString(uint8_t x, uint8_t y, const char *str);

/**
 * @brief  显示一个有符号整数（十进制）
 */
void BSP_OLED_ShowNumber(uint8_t x, uint8_t y, int32_t num, uint8_t len);

#endif /* __BSP_OLED_H */
