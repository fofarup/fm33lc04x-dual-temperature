#include "main.h"
#include "uart0_rxtx.h"
#include <stdarg.h>
#include <stdio.h>

void UART0_Printf(const char *format, ...)
{
    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    for (int i = 0; buffer[i] != '\0'; i++)
    {
        FL_UART_WriteTXBuff(UART0, buffer[i]);
        while (FL_SET != FL_UART_IsActiveFlag_TXBuffEmpty(UART0));
    }
}


// 串口发送一个字符
void UART_SendChar(uint8_t ch)
{
    FL_UART_WriteTXBuff(UART0, ch);
    while (FL_UART_IsActiveFlag_TXBuffEmpty(UART0) == 0);
}

// 串口发送字符串
void UART_SendString(char *str)
{
    while (*str)
    {
        UART_SendChar(*str++);
    }
}

// 串口发送浮点数
void UART_SendFloat(float value)
{
    char buffer[20];
    int intPart = (int)value;
    int fracPart = (int)((value - intPart) * 100); // 保留两位小数
    
    sprintf(buffer, "%d.%02d", intPart, fracPart);
    UART_SendString(buffer);
}

void Test_Uart0(void)
{
    volatile uint8_t tmp08;

    //初始化uartx配置

    while(1)
    {
        //发送HELLOWORD
        //UART0_Printf("HELLOWORD\r\n");

        //延时1秒
        //FL_DelayMs(1000);

        //转发接收到的数据
        if(FL_SET == FL_UART_IsActiveFlag_RXBuffFull(UART0))
        {
            tmp08 = FL_UART_ReadRXBuff(UART0);
            FL_UART_WriteTXBuff(UART0, tmp08);
        }
    }
}
int fputc(int ch, FILE *f) {
   
	
    FL_UART_WriteTXBuff(UART0, (uint32_t)ch);
	  while (FL_UART_IsActiveFlag_TXBuffEmpty(UART0) == 0);
    // 发送字符
    return ch;
}
