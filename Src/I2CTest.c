#include "I2CTest.h"


/*----------- IO引脚操作 -----------*/
// 第一路I2C: PA8--SCL, PA7--SDA
// 第二路I2C: PA10--SCL, PA9--SDA

// 第一路I2C (PA7-SDA, PA8-SCL)
#define SDA1_IN()                   GPIOA->FCR &= ~(0x3 << 14); \
                                    GPIOA->INEN |= (0x1 << 7);  //PA7功能选择输入，且输入使能
                
#define SDA1_OUT()                  GPIOA->FCR = GPIOA->FCR & ~(0x3 << 14) | (0x1 << 14); \
                                    GPIOA->INEN &= ~(0x1 << 7);   //PA7功能选择输出，且输入关闭

#define SCL1_OUT()                  GPIOA->FCR = GPIOA->FCR & ~(0x3 << 16) | (0x1 << 16);\
                                    GPIOA->INEN &= ~(0x1 << 8);   //PA8功能选择输出，且输入关闭

#define SCL1_IN()                   GPIOA->FCR &=  ~(0x3 << 16);\
                                    GPIOA->INEN |= (0x1 << 8);  //PA8功能选择输入，且输入使能

#define SCL1_WRITE1                 (GPIOA->DSET = (0x1 << 8))
#define SCL1_WRITE0                 (GPIOA->DRST = (0x1 << 8))
                            
#define SDA1_WRITE1                 (GPIOA->DSET = (0x1 << 7))
#define SDA1_WRITE0                 (GPIOA->DRST = (0x1 << 7))
  
#define SDA1_READ()                 ((GPIOA->DIN & (0x1 << 7)) >> 7)
#define SCL1_READ()                 ((GPIOA->DIN & (0x1 << 8)) >> 8)

// 第二路I2C (PA9-SDA, PA10-SCL)
#define SDA2_IN()                   GPIOA->FCR &= ~(0x3 << 18); \
                                    GPIOA->INEN |= (0x1 << 9);  //PA9功能选择输入，且输入使能
                
#define SDA2_OUT()                  GPIOA->FCR = GPIOA->FCR & ~(0x3 << 18) | (0x1 << 18); \
                                    GPIOA->INEN &= ~(0x1 << 9);   //PA9功能选择输出，且输入关闭

#define SCL2_OUT()                  GPIOA->FCR = GPIOA->FCR & ~(0x3 << 20) | (0x1 << 20);\
                                    GPIOA->INEN &= ~(0x1 << 10);   //PA10功能选择输出，且输入关闭

#define SCL2_IN()                   GPIOA->FCR &=  ~(0x3 << 20);\
                                    GPIOA->INEN |= (0x1 << 10);  //PA10功能选择输入，且输入使能

#define SCL2_WRITE1                 (GPIOA->DSET = (0x1 << 10))
#define SCL2_WRITE0                 (GPIOA->DRST = (0x1 << 10))
                            
#define SDA2_WRITE1                 (GPIOA->DSET = (0x1 << 9))
#define SDA2_WRITE0                 (GPIOA->DRST = (0x1 << 9))
  
#define SDA2_READ()                 ((GPIOA->DIN & (0x1 << 9)) >> 9)
#define SCL2_READ()                 ((GPIOA->DIN & (0x1 << 10)) >> 10)

// 兼容旧代码的宏定义
#define SDA_IN()                    SDA1_IN()
#define SDA_OUT()                   SDA1_OUT()
#define SCL_OUT()                   SCL1_OUT()
#define SCL_IN()                    SCL1_IN()
#define SCL_WRITE1                  SCL1_WRITE1
#define SCL_WRITE0                  SCL1_WRITE0
#define SDA_WRITE1                  SDA1_WRITE1
#define SDA_WRITE0                  SDA1_WRITE0
#define SDA_READ()                  SDA1_READ()
#define SCL_READ()                  SCL1_READ()

/*----------- 私有函数 -----------*/ 
//发送起始位
void SoftI2C_Start(uint8_t channel)
{
    if(channel == I2C_CHANNEL_1)
    {
        SDA1_WRITE1;
        SDA1_OUT();
       
        FL_DelayUs(DELAY_T);
    
        SCL1_WRITE1;
        FL_DelayUs(DELAY_T);
    
        SDA1_WRITE0;   //SCL=1时，SDA=1->0,为起始位
        FL_DelayUs(DELAY_T);
    
        SCL1_WRITE0;
        FL_DelayUs(DELAY_T);
    }
    else if(channel == I2C_CHANNEL_2)
    {
        SDA2_WRITE1;
        SDA2_OUT();
       
        FL_DelayUs(DELAY_T);
    
        SCL2_WRITE1;
        FL_DelayUs(DELAY_T);
    
        SDA2_WRITE0;   //SCL=1时，SDA=1->0,为起始位
        FL_DelayUs(DELAY_T);
    
        SCL2_WRITE0;
        FL_DelayUs(DELAY_T);
    }
}

//发送停止位
void SoftI2C_Stop(uint8_t channel)
{
    if(channel == I2C_CHANNEL_1)
    {
        SDA1_OUT();
        SDA1_WRITE0;
        FL_DelayUs(DELAY_T);
    
        SCL1_WRITE1;
        FL_DelayUs(DELAY_T);
    
        SDA1_WRITE1;   //SCL=1时，SDA=0->1，为停止位
        FL_DelayUs(DELAY_T);
    
        SCL1_WRITE0;
        SDA1_IN();       //释放SDA
    }
    else if(channel == I2C_CHANNEL_2)
    {
        SDA2_OUT();
        SDA2_WRITE0;
        FL_DelayUs(DELAY_T);
    
        SCL2_WRITE1;
        FL_DelayUs(DELAY_T);
    
        SDA2_WRITE1;   //SCL=1时，SDA=0->1，为停止位
        FL_DelayUs(DELAY_T);
    
        SCL2_WRITE0;
        SDA2_IN();       //释放SDA
    }
}

//发送8位数据位并等待ACK
bool SoftI2C_Out(uint8_t channel, uint8_t data)
{
    uint8_t i;
    uint16_t cnt = 0;

    if(channel == I2C_CHANNEL_1)
    {
        SDA1_OUT();
        
        for(i=0; i<8; i++)
        {
            (data & 0x80) ? SDA1_WRITE1 : SDA1_WRITE0;
            FL_DelayUs(DELAY_T);
            SCL1_WRITE1;
            FL_DelayUs(DELAY_T);
            
            SCL1_WRITE0;
            FL_DelayUs(DELAY_T);
            
            data <<= 1;
        }
         
        SDA1_IN();    //第九个bit，释放SDA，悬空SDA，等待从机将SDA拉低 
        FL_DelayUs(DELAY_T);
        
        SCL1_WRITE1;
        SCL1_IN();
        while(SCL1_READ() == 0);     //从机如果有SCL延展，等待从机延展结束
        SCL1_OUT();
        
        SCL1_WRITE1;      //第九个bit，主机为从机提供时钟，高电平
        
        //等待ack
        while(SDA1_READ() != 0 && cnt < 100)
        {
            cnt++;
        }
        
        SCL1_WRITE0;
    }
    else if(channel == I2C_CHANNEL_2)
    {
        SDA2_OUT();
        
        for(i=0; i<8; i++)
        {
            (data & 0x80) ? SDA2_WRITE1 : SDA2_WRITE0;
            FL_DelayUs(DELAY_T);
            SCL2_WRITE1;
            FL_DelayUs(DELAY_T);
            
            SCL2_WRITE0;
            FL_DelayUs(DELAY_T);
            
            data <<= 1;
        }
         
        SDA2_IN();    //第九个bit，释放SDA，悬空SDA，等待从机将SDA拉低 
        FL_DelayUs(DELAY_T);
        
        SCL2_WRITE1;
        SCL2_IN();
        while(SCL2_READ() == 0);     //从机如果有SCL延展，等待从机延展结束
        SCL2_OUT();
        
        SCL2_WRITE1;      //第九个bit，主机为从机提供时钟，高电平
        
        //等待ack
        while(SDA2_READ() != 0 && cnt < 100)
        {
            cnt++;
        }
        
        SCL2_WRITE0;
    }
    
    if(cnt == 100)
    {
        return false;   // No ACK
    }
    else
    {
        return true;    // ACK
    }
}

//接收8位数据位并发送ACK
uint8_t SoftI2C_In(uint8_t channel, bool ack)
{
    uint8_t i;
    uint8_t tmp = 0;
    
    if(channel == I2C_CHANNEL_1)
    {
        SCL1_WRITE0;
        SDA1_IN();
        FL_DelayUs(DELAY_T);
        
        for(i=0; i<8; i++)
        {
            SCL1_WRITE1;
            FL_DelayUs(DELAY_T);
    
            tmp = (SDA1_READ() == 0) ? (tmp << 1) : (tmp << 1 | 1);
            SCL1_WRITE0;
            FL_DelayUs(DELAY_T);
        }
      
        //发送ack
        SDA1_OUT();
        
        if(ack)
        {
            SDA1_WRITE0;
            FL_DelayUs(DELAY_T);
    
            SCL1_WRITE1;
            FL_DelayUs(DELAY_T);
    
            SCL1_WRITE0;
        }
        else
        {
            SDA1_WRITE1;
            FL_DelayUs(DELAY_T);
    
            SCL1_WRITE1;
            FL_DelayUs(DELAY_T);
    
            SCL1_WRITE0;
        }
    }
    else if(channel == I2C_CHANNEL_2)
    {
        SCL2_WRITE0;
        SDA2_IN();
        FL_DelayUs(DELAY_T);
        
        for(i=0; i<8; i++)
        {
            SCL2_WRITE1;
            FL_DelayUs(DELAY_T);
    
            tmp = (SDA2_READ() == 0) ? (tmp << 1) : (tmp << 1 | 1);
            SCL2_WRITE0;
            FL_DelayUs(DELAY_T);
        }
      
        //发送ack
        SDA2_OUT();
        
        if(ack)
        {
            SDA2_WRITE0;
            FL_DelayUs(DELAY_T);
    
            SCL2_WRITE1;
            FL_DelayUs(DELAY_T);
    
            SCL2_WRITE0;
        }
        else
        {
            SDA2_WRITE1;
            FL_DelayUs(DELAY_T);
    
            SCL2_WRITE1;
            FL_DelayUs(DELAY_T);
    
            SCL2_WRITE0;
        }
    }

    return tmp;
}                             

/*----------- API -----------*/
//初始化软件I2C                                    
void SoftI2C_Init(uint8_t channel)
{
    FL_GPIO_InitTypeDef GPIO_InitStruct;
    
    if(channel == I2C_CHANNEL_1 || channel == 255) // 255用于兼容旧代码
    {
        /* 初始化SCL引脚 */
        GPIO_InitStruct.pin = FL_GPIO_PIN_8;  // PA8--SCL
        /* 配置引脚的模式：输出模式 */
        GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
        /* 配置引脚的输出方式：开漏输出 */
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_OPENDRAIN;
        /* 配置引脚的上下拉功能：禁止 */
        GPIO_InitStruct.pull = FL_DISABLE;
        /* 配置引脚的复用功能：禁止 */
        GPIO_InitStruct.remapPin = FL_DISABLE;
        /* 初始化SCL引脚 */
        FL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        
        /* 初始化SDA引脚 */
        GPIO_InitStruct.pin = FL_GPIO_PIN_7;  // PA7--SDA
        FL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        
        //开始时SCL拉低，SDA释放
        SCL1_OUT();
        SCL1_WRITE0;
        SDA1_IN();
    }
    
    if(channel == I2C_CHANNEL_2 || channel == 255) // 255用于兼容旧代码
    {
        /* 初始化SCL引脚 */
        GPIO_InitStruct.pin = FL_GPIO_PIN_10;  // PA10--SCL
        /* 配置引脚的模式：输出模式 */
        GPIO_InitStruct.mode = FL_GPIO_MODE_OUTPUT;
        /* 配置引脚的输出方式：开漏输出 */
        GPIO_InitStruct.outputType = FL_GPIO_OUTPUT_OPENDRAIN;
        /* 配置引脚的上下拉功能：禁止 */
        GPIO_InitStruct.pull = FL_DISABLE;
        /* 配置引脚的复用功能：禁止 */
        GPIO_InitStruct.remapPin = FL_DISABLE;
        /* 初始化SCL引脚 */
        FL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        
        /* 初始化SDA引脚 */
        GPIO_InitStruct.pin = FL_GPIO_PIN_9;  // PA9--SDA
        FL_GPIO_Init(GPIOA, &GPIO_InitStruct);
        
        //开始时SCL拉低，SDA释放
        SCL2_OUT();
        SCL2_WRITE0;
        SDA2_IN();
    }
}

/** 
  * @brief 软件I2C写数据
  *
  * @param  channel   I2C通道
  * @param  addr      要写入的数据地址
  * @param  buf       数据缓存指针
  * @param  len       要写入的长度
  */
bool SoftI2C_Write(uint8_t channel, uint16_t addr, bool addr16b, uint8_t *buf, uint32_t len)
{
    int i;
    
    //发送起始位
    SoftI2C_Start(channel);
    
    //发送器件地址和写命令
    SoftI2C_Out(channel, (uint8_t)(MY_DEV_ADDR << 1 | 0));
    
    //发送要写的地址
    if(addr16b)
    {
        if(!SoftI2C_Out(channel, addr>>8)) return false;
    }
    if(!SoftI2C_Out(channel, addr)) return false;
    
    //发送数据
    for(i=0; i<len; i++)
    {
        if(!SoftI2C_Out(channel, buf[i])) return false;
    }
    
    //发送结束位
    SoftI2C_Stop(channel);
    
    return true;
}

/** 
  * @brief 软件I2C读数据
  *
  * @param  channel   I2C通道
  * @param  addr      要读取的寄存器地址
  * @param  buf       数据缓存指针
  * @param  len       要读取的长度
  */
bool SoftI2C_Read(uint8_t channel, uint16_t addr, bool addr16b, uint8_t *buf, uint32_t len)
{
    int i;
    
    //发送起始位
    SoftI2C_Start(channel);
    
    //发送器件地址和写命令
    if(!SoftI2C_Out(channel, (uint8_t)(MY_DEV_ADDR << 1 | 0))) return false;
    
    //发送要读取的地址
    if(addr16b)
    {
        if(!SoftI2C_Out(channel, addr>>8)) return false;
    }
    if(!SoftI2C_Out(channel, addr)) return false;
    
    //重新发送起始位
    SoftI2C_Start(channel);
    
    //发送器件地址和读命令
    if(!SoftI2C_Out(channel, (uint8_t)(MY_DEV_ADDR << 1 | 1))) return false;
    
    //读取数据
    for(i=0; i<len; i++)
    {
        buf[i] = SoftI2C_In(channel, i < len-1 ? true : false);
    }
    
    //发送结束位
    SoftI2C_Stop(channel);
    
    return true;
}

/**-----------------------------------------------------------------------
  * @brief  I2C发送位（起始位、重新开始位、停止位）
  * @param  channel: I2C通道
  * @param  bit: 位类型 (STARTBIT, RESTARTBIT, STOPBIT)
  * @retval 无
  * @note   用于T117传感器通信
-------------------------------------------------------------------------*/
void I2C_Send_Bit(uint8_t channel, uint8_t bit)
{
    switch(bit)
    {
        case STARTBIT:
            SoftI2C_Start(channel);
            break;
        
        case RESTARTBIT:
            SoftI2C_Start(channel);
            break;
        
        case STOPBIT:
            SoftI2C_Stop(channel);
            break;
        
        default:
            break;
    }
}

/**-----------------------------------------------------------------------
  * @brief  I2C发送字节
  * @param  channel: I2C通道
  * @param  byte: 要发送的字节
  * @retval 无
  * @note   用于T117传感器通信
-------------------------------------------------------------------------*/
void I2C_Send_Byte(uint8_t channel, uint8_t byte)
{
    SoftI2C_Out(channel, byte);
}

/**-----------------------------------------------------------------------
  * @brief  I2C接收字节
  * @param  channel: I2C通道
  * @param  byte: 接收到的字节存储位置
  * @retval 无
  * @note   用于T117传感器通信
-------------------------------------------------------------------------*/
void I2C_Receive_Byte(uint8_t channel, uint8_t *byte)
{
    *byte = SoftI2C_In(channel, true);
}

/**-----------------------------------------------------------------------
  * @brief  计算多字节数组的校验和
  * @param  serial：字节数组指针
  * @param  length：字节数组的长度
  * @retval 校验和（CRC）
-------------------------------------------------------------------------*/
uint8_t MY_CRC8(uint8_t *serial, uint8_t length) 
{
    uint8_t result = 0x00;
    uint8_t pDataBuf;
    uint8_t i;

    while(length--) {
        pDataBuf = *serial++;
        for(i=0; i<8; i++) {
            if((result^(pDataBuf))&0x01) {
                result ^= 0x18;
                result >>= 1;
                result |= 0x80;
            }
            else {
                result >>= 1;
            }
            pDataBuf >>= 1;
        }
    }
		
    return result;
}

/**-----------------------------------------------------------------------
  * @brief  启动温度测量
  * @param  channel: I2C通道
  * @retval 无
  * @note   此函数通过I2C总线向T117温度传感器发送单次温度转换命令
  *         命令发送后传感器开始温度转换，需等待转换完成
  *         转换完成后可以调用读取函数获取温度值
-------------------------------------------------------------------------*/
void T117_ConvertTemp(uint8_t channel)  
{	 
    // 1. 发送I2C起始位，标志一个新的通信开始
    I2C_Send_Bit(channel, STARTBIT);
    
    // 2. 发送设备地址（7位地址）和1位读写位为0表示写操作
    I2C_Send_Byte(channel, (T117_I2C_ADDR<<1) & 0xfe);             
    
    // 3. 发送命令寄存器地址（温度转换命令）
    I2C_Send_Byte(channel, Temp_Cmd);
    
    // 4. 发送单次转换命令（设置为单次转换模式）
    I2C_Send_Byte(channel, SINGLE_CONVERT);
    
    // 5. 发送I2C停止位，结束本次通信
    I2C_Send_Bit(channel, STOPBIT);
}

/**-----------------------------------------------------------------------
  * @brief  等待转换完成并读取温度，配合@ConvertTemp函数使用
  * @param  channel: I2C通道
  * @param  iTemp：返回的16位温度测量值
  * @retval I2C操作状态，1成功，0失败
-------------------------------------------------------------------------*/
int T117_ReadTempWaiting(uint8_t channel, uint16_t *iTemp)
{
	unsigned char data1[3];
	/*读3个字节。前两个是温度转换结果的两个字节，第三个是校验和--CRC*/	
	
	I2C_Send_Bit(channel, STARTBIT);
	I2C_Send_Byte(channel, (T117_I2C_ADDR<<1) & 0xfe);
	I2C_Send_Byte(channel, 0x00);
	
	I2C_Send_Bit(channel, RESTARTBIT);
	I2C_Send_Byte(channel, (T117_I2C_ADDR<<1) | 0x01);
	I2C_Receive_Byte(channel, &data1[0]);
	I2C_Receive_Byte(channel, &data1[1]);
	
	// 最后一个字节接收完成后发送NACK
	data1[2] = SoftI2C_In(channel, false);
	
	I2C_Send_Bit(channel, STOPBIT);
	
	/*计算接收的前两个字节的校验和，并与接收的第3个CRC字节比较。*/	
	if(data1[2] != MY_CRC8(data1, 2))
    {	
		return 0;  /*CRC验证失败*/
    }	
	
    *iTemp=(uint16_t)data1[1]<<8 | data1[0];		
	
    return 1;		
}

/**-----------------------------------------------------------------------
  * @brief  获取温度值（摄氏度）
  * @param  channel: I2C通道
  * @retval 温度值（浮点数，单位：摄氏度）
  * @note   此函数完成整个温度测量过程，包括启动转换、等待和读取结果
-------------------------------------------------------------------------*/
float T117_GetTemperature(uint8_t channel)
{
    uint16_t tempRaw;
    float temperature;
    
    // 启动温度转换
    T117_ConvertTemp(channel);
    
    // 等待转换完成（延时约10ms，根据配置的平均次数可能需要调整）
    FL_DelayMs(10);
    
    // 读取温度值
    if(T117_ReadTempWaiting(channel, &tempRaw))
    {
        // T117Z 的温度寄存器是有符号 16 位补码，以 25 °C 为零点。
        int32_t signedRaw = (int32_t)tempRaw;
        if ((tempRaw & 0x8000u) != 0u)
        {
            signedRaw -= 65536L;
        }
        temperature = (float)signedRaw / 256.0f + 25.0f;
        return temperature;
    }
    else
    {
        // 读取失败返回一个错误值
        return -273.15f; // 绝对零度，表示读取错误
    }
}

/**-----------------------------------------------------------------------
  * @brief  I2C测试函数 - 通道1
  * @param  无
  * @retval 测试结果，0表示失败，1表示成功
  * @note   此函数用于测试通道1的T117传感器是否正常工作
-------------------------------------------------------------------------*/
uint8_t I2CTest(void)
{
    float temp;
    
    // 初始化I2C通道1
    SoftI2C_Init(I2C_CHANNEL_1);
    
    // 获取温度
    temp = T117_GetTemperature(I2C_CHANNEL_1);
    
    // 检查温度是否在合理范围内（-40°C到125°C是T117传感器的工作范围）
    if(temp > -40.0f && temp < 125.0f)
    {
        return 1; // 测试成功
    }
    else
    {
        return 0; // 测试失败
    }
}

/**-----------------------------------------------------------------------
  * @brief  I2C测试函数 - 通道2
  * @param  无
  * @retval 测试结果，0表示失败，1表示成功
  * @note   此函数用于测试通道2的T117传感器是否正常工作
-------------------------------------------------------------------------*/
uint8_t I2CTest_Channel2(void)
{
    float temp;
    
    // 初始化I2C通道2
    SoftI2C_Init(I2C_CHANNEL_2);
    
    // 获取温度
    temp = T117_GetTemperature(I2C_CHANNEL_2);
    
    // 检查温度是否在合理范围内（-40°C到125°C是T117传感器的工作范围）
    if(temp > -40.0f && temp < 125.0f)
    {
        return 1; // 测试成功
    }
    else
    {
        return 0; // 测试失败
    }
}
