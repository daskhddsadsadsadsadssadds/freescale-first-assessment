/**
 ******************************************************************************
 * @file    bsp_uart.h
 * @brief   串口调试模块（UART1，PA9=TX, PA10=RX），对接 VOFA+ 上位机
 *
 * 约定波特率 115200-8-N-1。
 * 数据帧格式：以帧尾 "\r\n"（0x0D 0x0A）结尾的 ASCII 浮点序列，
 * 通道间用 ',' 分隔，可直接用 VOFA+ 的 JustFloat/ASCII 协议解析。
 ******************************************************************************
 */
#ifndef __BSP_UART_H
#define __BSP_UART_H

#include "stdint.h"

/* 顶层接口 ---------------------------------------------------------------- */

/**
 * @brief  初始化调试串口（UART1，115200）
 */
void BSP_UART_Init(void);

/**
 * @brief  发送字符串
 * @param  str  以 '\0' 结尾的字符串
 */
void BSP_UART_SendString(const char *str);

/**
 * @brief  发送一组浮点数据（自动加帧尾 \r\n，供 VOFA+ 解析）
 * @param  data  浮点数组指针
 * @param  n     数据个数（即通道数）
 * @note   例：BSP_UART_SendFloatVofa(arr, 4) 发送 "a,b,c,d\r\n"
 */
void BSP_UART_SendFloatVofa(const float *data, uint16_t n);

/**
 * @brief  阻塞发送单字节（供 printf 重定向使用）
 */
void BSP_UART_PutChar(uint8_t ch);

#endif /* __BSP_UART_H */
