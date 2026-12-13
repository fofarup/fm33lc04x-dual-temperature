#include "main.h"
#include "I2CTest.h"
#include <stdio.h>
#include "uart0_rxtx.h"

float wendu1; // 第一路温度传感器
float wendu2; // 第二路温度传感器

int main(void)
{
	
	  FL_Init();
    // 系统初始化
    MF_Clock_Init();
    MF_Config_Init();
    printf("ping 1\r\n");
	  IIC_ON;
    
   
    // 测试IIC是否启用成功
//    printf("Testing IIC communication...\r\n");
//    bsp_IIC_Start();
//    printf("IIC Start signal sent.\r\n");
//    
//    // 检查ACK信号
//    if (bsp_IIC_WaitAck()) {
//        printf("ACK received. IIC communication is working.\r\n");
//    } else {
//        printf("ACK not received. IIC communication failed!\r\n");
//    }
//    
//    bsp_IIC_Stop();
//    printf("IIC Stop signal sent.\r\n");

	   
    while (1)
    { 
        // 读取第一路温度传感器
        wendu1 = T117_GetTemperature(I2C_CHANNEL_1);
        
        // 读取第二路温度传感器
        wendu2 = T117_GetTemperature(I2C_CHANNEL_2);
        
        // 打印两个传感器的温度值
        printf("Temperature1: %.1f, Temperature2: %.1f  \r\n", wendu1, wendu2);
        
        // 延时1秒
        FL_DelayMs(1000);
    }
}
