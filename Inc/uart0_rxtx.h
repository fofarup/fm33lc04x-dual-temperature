#ifndef __UART_H__
#define __UART_H__
#include "fm33lc0xx_fl.h"

void Test_Uart0(void);
//extern void Test_Uart1();
//extern void Test_Uart4();
//extern void Test_Uart5();
void UART_SendFloat(float value);

void UART_SendChar(uint8_t ch);

#endif
