/**
 ******************************************************************************
 * @file    bsp_uart.c
 * @brief   串口调试实现（UART1，115200），对接 VOFA+
 ******************************************************************************
 */
#include "bsp_uart.h"
#include "stdio.h"
#include "string.h"

#include "main.h"
extern UART_HandleTypeDef huart1;

void BSP_UART_Init(void)
{
    /* UART1 由 CubeMX 在 main.c 初始化（MX_USART1_UART_Init），此处可留空 */
}

void BSP_UART_SendString(const char *str)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)str, strlen(str), 100);
}

/**
 * @brief  发送浮点序列给 VOFA+（ASCII 协议，帧尾 \r\n）
 */
void BSP_UART_SendFloatVofa(const float *data, uint16_t n)
{
    char buf[128];
    int pos = 0;
    for (uint16_t i = 0; i < n; i++)
    {
        if (pos >= (int)sizeof(buf) - 12) break;
        pos += snprintf(&buf[pos], sizeof(buf) - pos, "%.3f,", (double)data[i]);
    }
    /* 去掉最后一个逗号，补帧尾 */
    if (pos > 0) buf[--pos] = '\0';
    strcat(buf, "\r\n");
    BSP_UART_SendString(buf);
}

void BSP_UART_PutChar(uint8_t ch)
{
    HAL_UART_Transmit(&huart1, &ch, 1, 100);
}

/* printf 重定向（可选，需在 main 开启微库或 retarget） */
#ifdef __GNUC__
int _write(int fd, char *ptr, int len)
{
    for (int i = 0; i < len; i++) BSP_UART_PutChar((uint8_t)ptr[i]);
    return len;
}
#endif
