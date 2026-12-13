#ifndef __I2CTEST_H__
#define __I2CTEST_H__

#include "main.h"
#include "fm33lc0xx_fl.h"
#include <stdbool.h>
#include <stdint.h>
#include "fm33lc0xx_fl_conf.h"
#include "fm33lc0xx_fl_def.h"


#define IIC_ON   FL_GPIO_SetOutputPin(GPIOC, FL_GPIO_PIN_12)    //
#define IICL_OFF  FL_GPIO_ResetOutputPin(GPIOC, FL_GPIO_PIN_12)  //

#define DELAY_T         1       // (us)时钟延时，调整通信波特率大小

// 定义两路I2C通道
#define I2C_CHANNEL_1   0       // 第一路I2C (PA7-SDA, PA8-SCL)
#define I2C_CHANNEL_2   1       // 第二路I2C (PA9-SDA, PA10-SCL)

/*----------- I2C定义 -----------*/
#define MY_DEV_ADDR     0x50    // EEPROM设备地址，7位，不包含读写位

// T117Z温度传感器定义
#define T117_I2C_ADDR   0x40    // T117Z的地址0x40(ADDR接地的IIC地址)
#define STARTBIT        0
#define RESTARTBIT      1
#define STOPBIT         2

// I2C操作定义
#define I2CREAD         1       // I2C读操作
#define I2CWRITE        0       // I2C写操作

// T117Z寄存器地址
typedef enum 
{
    Temp_lsb             = 0x00,   //
    Temp_msb             = 0x01,   //
    Crc_temp             = 0x02,   //
    Status               = 0x03,   //
    Temp_Cmd             = 0x04,   // 默认值0x40，停止连续温度测量
    Temp_Cfg             = 0x05,   // 默认值0x69，每秒1次，AVG_8，启用低功耗
    Alert_Mode           = 0x06,   // 默认值0x00，报警关，报警模式为TL，报警输出低电平有效，标志位表示温度报警
    Th_lsb               = 0x07,
    Th_msb               = 0x08,
    Tl_lsb               = 0x09,
    Tl_msb               = 0x0A,
    Crc_scratch          = 0x0B,
    EE_Cmd               = 0x17,   // 默认值0x00，无操作
    Romcode1             = 0x18,
    Romcode2             = 0x19,
    Romcode3             = 0x1A,
    Romcode4             = 0x1B,
    Romcode5             = 0x1C,
    Romcode6             = 0x1D,
    Romcode7             = 0x1E,
    crc_romcode          = 0x1F,
} REG;

// T117Z命令定义
typedef enum 
{
    // Temp_Cmd
    // 测量模式
    CONTI_CONVERT        = 0x00,   // 连续测量温度
    STOP_CONVERT         = 0x40,   // 停止测量温度
    SINGLE_CONVERT       = 0xc0,   // 单次测量温度
    // 加热模式
    OFF_HEATING          = 0xf0,   // 位置0，加热关闭
    ON_HEATING           = 0x0A,   // 加热开启
    
    // Temp_Cfg
    // 测量频率
    FRE_8times           = 0x00,   // 每秒8次
    FRE_4times           = 0x20,   // 每秒4次
    FRE_2times           = 0x40,   // 每秒2次
    FRE_1times           = 0x60,   // 每秒1次
    
    FRE_2s               = 0x80,   // 每2秒1次
    FRE_4s               = 0xa0,   // 每4秒1次
    FRE_8s               = 0xc0,   // 每8秒1次
    FRE_16s              = 0xe0,   // 每16秒1次
    // 平均次数
    AVG_1                = 0xe7,   // 位置0，转换时间2.1ms
    AVG_8                = 0x08,   // 转换时间5.2ms
    AVG_16               = 0x10,   // 转换时间8.5ms
    AVG_32               = 0x18,   // 转换时间15.3ms
    // 低功耗模式
    OFF_PD               = 0xfe,   // 位置0，禁用低功耗模式
    ON_PD                = 0x01,   // 启用低功耗模式
    
    // EE_Cmd
    EE_DOWN              = 0xb6,   // 装载EE值到寄存器
    EE_COPY              = 0x08,   // 将寄存器中的值保存到EE中
    EE_RESET             = 0x6a,   // 软复位,装载EE值到寄存器,有EE对应的部分，寄存器值恢复成EE中的值，无EE对应的部分，寄存器值恢复成默认值
    
    // Alert_Mode 
    // 报警开关
    OFF_ALERT            = 0x00,   // 位0，报警关
    ON_ALERT             = 0x80,   // 报警开
    // Mode
    TL_CLEAR             = 0xbf,   // 位置0，TL为报警清除温度阈值
    TL_ALERT             = 0x40,   // TL为报警触发温度阈值
    // 极性
    ALERT_LO             = 0xdf,   // 位置0，低电平有效
    ALERT_HI             = 0x20,   // 高电平有效
    // 报警端口模式选择
    ALERT_IO             = 0xef,   // 位置0，输出温度报警
    CONVERT_FINI         = 0x10,   // 输出测量完成标志
} I2C_CMD;

/*----------- API -----------*/
// 初始化软件I2C                                    
void SoftI2C_Init(uint8_t channel);
uint8_t I2CTest(void);
uint8_t I2CTest_Channel2(void);

// 基础函数
void SoftI2C_Start(uint8_t channel);
void SoftI2C_Stop(uint8_t channel);
uint8_t SoftI2C_In(uint8_t channel, bool ack);
bool SoftI2C_Out(uint8_t channel, uint8_t data);

// 软件I2C写数据
bool SoftI2C_Write(uint8_t channel, uint16_t addr, bool addr16b, uint8_t *buf, uint32_t len);

// 软件I2C读数据
bool SoftI2C_Read(uint8_t channel, uint16_t addr, bool addr16b, uint8_t *buf, uint32_t len);

// T117Z温度传感器函数
void I2C_Send_Bit(uint8_t channel, uint8_t bit);
void I2C_Send_Byte(uint8_t channel, uint8_t byte);
void I2C_Receive_Byte(uint8_t channel, uint8_t *byte);
uint8_t MY_CRC8(uint8_t *serial, uint8_t length);
void T117_ConvertTemp(uint8_t channel);
int T117_ReadTempWaiting(uint8_t channel, uint16_t *iTemp);
float T117_GetTemperature(uint8_t channel);

#endif
