/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include "AD7195.h"     // AD7195 definitions.
#include "ad_spi.h"
#include "delay.h"
#include "log_usart.h"
#include "cmd_ads.h"

// GPIO_ReadInputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)读的是GPIOx_IDR,读的是当IO口设置为输入状态时候的IO口值
// GPIO_ReadOutputDataBit(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)读的是GPIOx_ODR，读的是当IO口设置为输出状态时候的IO口值 

#define AD7195_RDY_STATE GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_6)

/***************************************************************************//**
 * @brief Writes data into a register.
 *
 * @param registerAddress - Address of the register.
 * @param registerValue - Data value to write.
 * @param bytesNumber - Number of bytes to be written.
 * @param modifyCS - Allows Chip Select to be modified.
 *
 * @return none.
*******************************************************************************/
void AD7195_SetRegisterValue(unsigned char registerAddress,
                             unsigned long registerValue,
                             unsigned char bytesNumber,
                             unsigned char modifyCS)
{
    unsigned char writeCommand[5] = {0, 0, 0, 0, 0};
    unsigned char* dataPointer    = (unsigned char*)&registerValue;
    unsigned char bytesNr         = bytesNumber;
    
		// 给通信寄存器发送写入那个寄存器
    writeCommand[0] = AD7195_COMM_WRITE |
                      AD7195_COMM_ADDR(registerAddress);
    while(bytesNr > 0)
    {
        writeCommand[bytesNr] = *dataPointer;
        dataPointer ++;
        bytesNr --;
    }
    AD_SPI_Write(AD7195_SLAVE_ID * modifyCS, writeCommand, bytesNumber + 1);
}

/***************************************************************************//**
 * @brief Reads the value of a register.
 *
 * @param registerAddress - Address of the register.
 * @param bytesNumber - Number of bytes that will be read.
 * @param modifyCS    - Allows Chip Select to be modified.
 *
 * @return buffer - Value of the register.
*******************************************************************************/
unsigned long AD7195_GetRegisterValue(unsigned char registerAddress,
                                      unsigned char bytesNumber,
                                      unsigned char modifyCS)
{
    unsigned char registerWord[5] = {0, 0, 0, 0, 0}; 
    unsigned long buffer          = 0x0;
    unsigned char i               = 0;
    
		// 给通信寄存器发送读取那个寄存器
    registerWord[0] = AD7195_COMM_READ |
                      AD7195_COMM_ADDR(registerAddress);
		// 发4个一个写入四个读取
    AD_SPI_Read(AD7195_SLAVE_ID * modifyCS, registerWord, bytesNumber + 1);
    for(i = 1; i < bytesNumber + 1; i++) 
    {
        buffer = (buffer << 8) + registerWord[i];
    }
    
    return buffer;
}

/***************************************************************************//**
 * @brief Checks if the AD7195 part is present.
 *
 * @return status - Indicates if the part is present or not.
*******************************************************************************/
unsigned char AD7195_Init(void)
{
    unsigned char status = 1;
    unsigned char regVal = 0;
	  uint8_t gain = 0;
    
    AD_SPI_Init();
		Delay_Ms(1000);
//	  Log_Str(LOG_LVL_DEBUG, "ADSPI init complish");
    AD7195_Reset();
//	  Log_Str(LOG_LVL_DEBUG, "AD7195 reset complish");
    /* Allow at least 500 us before accessing any of the on-chip registers. */
//    Delay_Ms(1000);
	  // 获取ID寄存器的值 
    regVal = AD7195_GetRegisterValue(AD7195_REG_ID, 1, 1);
	  Log_Hex(LOG_LVL_DEBUG, "AD7195 ID is:", regVal);
    if( (regVal & AD7195_ID_MASK) != ID_AD7195)
    {
        status = 0;
    }
		
		AD7195_CheckBaseValtage();
		
		AD7195_StartBPDSW();
		
		//Delay_Ms(2000);
		
		//AD7195_Calibrate(AD7195_MODE_CAL_INT_ZERO, AD7195_CH_AIN3P_AIN4M);
		
		// 进行配置初始化
		// AD7195_Config_Init();
		gain = Cmd_Get_AG();
		if(gain == 2 || gain == 1)
		{
			gain = 3;
		}
		AD7195_RangeSetup(Cmd_Get_AP(), gain, Cmd_Get_AT());
		
    return status ;
}

/***************************************************************************//**
 * @brief Resets the device.
 *
 * @return none.
*******************************************************************************/
void AD7195_Reset(void)
{
    unsigned char registerWord[7];
    
    registerWord[0] = 0x01;
	  // 写入40个1进行复位
	  // F四个4 1111
	  // 10个FF
    registerWord[1] = 0xFF;
    registerWord[2] = 0xFF;
    registerWord[3] = 0xFF;
    registerWord[4] = 0xFF;
    registerWord[5] = 0xFF;
    registerWord[6] = 0xFF;
	  AD_SPI_Write(AD7195_SLAVE_ID, registerWord, 7);
}

/***************************************************************************//**
 * @brief Set device to idle or power-down.
 *
 * @param pwrMode - Selects idle mode or power-down mode.
 *                  Example: 0 - power-down
 *                           1 - idle
 *
 * @return none.
*******************************************************************************/
void AD7195_SetPower(unsigned char pwrMode)
{
     unsigned long oldPwrMode = 0x0;
     unsigned long newPwrMode = 0x0; 
 
     oldPwrMode = AD7195_GetRegisterValue(AD7195_REG_MODE, 3, 1);
     oldPwrMode &= ~(AD7195_MODE_SEL(0x7));
     newPwrMode = oldPwrMode | 
                  AD7195_MODE_SEL((pwrMode * (AD7195_MODE_IDLE)) |
                                  (!pwrMode * (AD7195_MODE_PWRDN)));
     AD7195_SetRegisterValue(AD7195_REG_MODE, newPwrMode, 3, 1);
}

/***************************************************************************//**
 * @brief Waits for RDY pin to go low.
 *
 * @return none.
*******************************************************************************/
void AD7195_WaitRdyGoLow(void)
{
    unsigned long timeOutCnt = 0xFFFFF;
	  while((!(AD7195_RDY_STATE)) && timeOutCnt--)
    {
        ;
    }
}

/***************************************************************************//**
 * @brief Selects the channel to be enabled.
 *
 * @param channel - Selects a channel.
 *  
 * @return none.
*******************************************************************************/
void AD7195_ChannelSelect(unsigned short channel)
{
    unsigned long oldRegValue = 0x0;
    unsigned long newRegValue = 0x0;   
    // 获取旧的寄存器值
	  // 2
    oldRegValue = AD7195_GetRegisterValue(AD7195_REG_CONF, 3, 1);
    oldRegValue &= ~(AD7195_CONF_CHAN(0xFF));
    newRegValue = oldRegValue | AD7195_CONF_CHAN(1 << channel);   
    AD7195_SetRegisterValue(AD7195_REG_CONF, newRegValue, 3, 1);
}

/***************************************************************************//**
 * @brief Performs the given calibration to the specified channel.
 *
 * @param mode - Calibration type.
 * @param channel - Channel to be calibrated.
 *
 * @return none.
*******************************************************************************/
void AD7195_Calibrate(unsigned char mode, unsigned char channel)
{
    unsigned long oldRegValue = 0x0;
    unsigned long newRegValue = 0x0;
    
    AD7195_ChannelSelect(channel);
    oldRegValue = AD7195_GetRegisterValue(AD7195_REG_MODE, 3, 1);
    oldRegValue &= ~AD7195_MODE_SEL(0x7);
    newRegValue = oldRegValue | AD7195_MODE_SEL(mode);
//    SPI_AD_CS_LOW(); 
    AD7195_SetRegisterValue(AD7195_REG_MODE, newRegValue, 3, 1); // CS is not modified.
//    AD7195_WaitRdyGoLow();
//    SPI_AD_CS_HIGH();
}

/***************************************************************************//**
 * @brief Selects the polarity of the conversion and the ADC input range.
 *
 * @param polarity - Polarity select bit. 
                     Example: 0 - bipolar operation is selected.
                              1 - unipolar operation is selected.
* @param range - Gain select bits. These bits are written by the user to select 
                 the ADC input range.     
 *
 * @return none.
*******************************************************************************/
void AD7195_RangeSetup(unsigned char polarity, unsigned char range,
	unsigned char acx)
{
    unsigned long oldRegValue = 0x0;
    unsigned long newRegValue = 0x0;
    
	  // 获取寄存器值
	  // 获取配置寄存器的值
	  // 0x50 --
	  // 读取
    oldRegValue = AD7195_GetRegisterValue(AD7195_REG_CONF, 3, 1);
    oldRegValue &= ~(AD7195_CONF_CHOP | AD7195_CONF_ACX | AD7195_CONF_UNIPOLAR |
                     AD7195_CONF_GAIN(0x7));
//	  oldRegValue &= ~(AD7195_CONF_CHOP | AD7195_CONF_ACX | AD7195_CONF_UNIPOLAR |
//                     AD7195_CONF_GAIN(0x7)| AD7195_CONF_CHAN(0xFF));
    newRegValue = oldRegValue | (acx * (AD7195_CONF_ACX | AD7195_CONF_CHOP)) |
                  (polarity * AD7195_CONF_UNIPOLAR) |
                  AD7195_CONF_GAIN(range); 
//		newRegValue = oldRegValue | 
//									(acx * (AD7195_CONF_ACX | AD7195_CONF_CHOP)) |
//                  (polarity * AD7195_CONF_UNIPOLAR) |
//                  AD7195_CONF_GAIN(range) | AD7195_CONF_CHAN(1 << AD7195_CH_AIN3P_AIN4M)
//									| AD7195_CONF_CHAN(1 << AD7195_CH_TEMP_SENSOR); 
	  // 设置寄存器值
    AD7195_SetRegisterValue(AD7195_REG_CONF, newRegValue, 3, 1);
}

/***************************************************************************//**
 * @brief Returns the result of a single conversion.
 *
 * @return regData - Result of a single analog-to-digital conversion.
*******************************************************************************/
unsigned long AD7195_SingleConversion(void)
{
	  // 单次转换模式
    unsigned long command = 0x0;
    unsigned long regData = 0x0;
 
	  // 单次转换
	  // 时钟初始化
	  // 滤波频率60Hz
	  // 出数据速率 = (MCLK/1024)/FS
	  // 斩波禁用，输出速率50Hz
	  // 4.92 * 1000000 / 1024 / 0x60(96) = 50 Hz
	  // 4.92 * 1000000 / 1024 / 10 = 
	  // 4804.6857 / 10 = 480.46 0x1E0
    command = AD7195_MODE_SEL(AD7195_MODE_SINGLE) | AD7195_MODE_CLKSRC(AD7195_CLK_INT) 
			| AD7195_MODE_RATE(0x060);    
    SPI_AD_CS_LOW();
    AD7195_SetRegisterValue(AD7195_REG_MODE, command, 3, 0); // CS is not modified.
    AD7195_WaitRdyGoLow();
	  // 获取数据寄存器值
    regData = AD7195_GetRegisterValue(AD7195_REG_DATA, 3, 0);
    SPI_AD_CS_HIGH();
    
    return regData;
}

/***************************************************************************//**
 * @brief Returns the average of several conversion results.
 *
 * @return samplesAverage - The average of the conversion results.
*******************************************************************************/
unsigned long AD7195_ContinuousReadAvg(unsigned char sampleNumber)
{
	 // 连续转换模式
    unsigned long samplesAverage = 0x0;
    unsigned long command = 0x0;
	  unsigned char count = 0x0;
    
	  // 传输模式
	  // 状态寄存器传输
	  // 选择时钟源 - 内部时钟源
	  // 传输速率
    command = AD7195_MODE_SEL(AD7195_MODE_CONT) | 
              AD7195_MODE_CLKSRC(AD7195_CLK_INT) |
              AD7195_MODE_RATE(0x060);
	  SPI_AD_CS_LOW();
    AD7195_SetRegisterValue(AD7195_REG_MODE, command, 3, 0); // CS is not modified.
    for(count = 0; count < sampleNumber; count ++)
    {
        AD7195_WaitRdyGoLow();
			  samplesAverage += AD7195_GetRegisterValue(AD7195_REG_DATA, 3, 0); // CS is not modified.
//			  Log_Ul(LOG_LVL_DEBUG, "weightc:", samplesAverage);
//				Log_Float(LOG_LVL_DEBUG, "weightcf:", (samplesAverage / 8388608.0 - 1) * 2.5 / 128 * 1000.0);
    }
	  SPI_AD_CS_HIGH();
    samplesAverage = samplesAverage / sampleNumber;
    
    return samplesAverage ;
}

/***************************************************************************//**
 * @brief Read data from temperature sensor and converts it to Celsius degrees.
 *
 * @return temperature - Celsius degrees.
*******************************************************************************/
unsigned long AD7195_TemperatureRead(void)
{
    unsigned char temperature = 0x0;
    unsigned long dataReg = 0x0;
    
	  // 通道使能
	  // 通道2
    AD7195_ChannelSelect(AD7195_CH_TEMP_SENSOR);
	
	  // 读取通道数据
    dataReg = AD7195_SingleConversion();
	
		Log_Hex(LOG_LVL_DEBUG, "temphex:", dataReg);
	
	  // 将数据转换为温度
	  // (29 + 273) * 2815 + 8388608 = 9238738  0x8CF8D2
	  // 0x800000 8388608
    dataReg -= 0x800000;
    dataReg /= 2815;   // Kelvin Temperature
    dataReg -= 273;    //Celsius Temperature
    temperature = (unsigned long) dataReg;
    
    return temperature;
}

// 0xA6
unsigned long AD7195_GetID(void)
{
	  return AD7195_GetRegisterValue(AD7195_REG_ID, 1, 1);
}

// 0x080060
unsigned long AD7195_GetMode(void)
{
		return AD7195_GetRegisterValue(AD7195_REG_MODE, 3, 1);
}

// 0x000117
unsigned long AD7195_GetConfig(void)
{
		return AD7195_GetRegisterValue(AD7195_REG_CONF, 3, 1);
}

// 0x80
unsigned long AD7195_GetStatus(void)
{
		return AD7195_GetRegisterValue(AD7195_REG_STAT, 1, 1);
}

unsigned long AD7195_GetGPOCON(void)
{
	  return AD7195_GetRegisterValue(AD7195_REG_GPOCON, 1, 1);
}

unsigned long AD7195_GetOffset(void)
{
		return AD7195_GetRegisterValue(AD7195_REG_OFFSET, 3, 1);
}

unsigned long AD7195_GetFullScale(void)
{
	  return AD7195_GetRegisterValue(AD7195_REG_FULLSCALE, 3, 1);
}

void AD7195_StartBPDSW(void)
{
	  unsigned long oldRegValue = 0x0;
    unsigned long newRegValue = 0x0;
	  // 获取GPOCON旧值
	  // 0x86 0x00
	  oldRegValue = AD7195_GetGPOCON();
	  
		oldRegValue &= ~(AD7195_GPOCON_BPDSW); 
	  // 设置新值
	  // 0x28 给通信寄存器发送
	  // 0x40设置GPOCON
	  newRegValue = oldRegValue | (AD7195_GPOCON_BPDSW);
	  AD7195_SetRegisterValue(AD7195_REG_GPOCON, newRegValue, 1, 1);
}

void AD7195_Config_Init(void)
{
	  unsigned long oldRegValue = 0x0;
    unsigned long newRegValue = 0x0;
	  // 获取Config旧值
	  // 0x00 0x01 0x17
	  oldRegValue = AD7195_GetConfig();
	  
	  // 通道清零
	  //oldRegValue &= ~((1 << 22) | AD7195_CONF_UNIPOLAR | AD7195_CONF_CHAN(0xFF) | AD7195_CONF_GAIN(0x7));
	  oldRegValue &= ~((1 << 22) | AD7195_CONF_UNIPOLAR | AD7195_CONF_GAIN(0x7));
	  // 设置新值
	  // 0x28 给通信寄存器发送
	  // 0x40设置GPOCON
	  // 交流激励使能
	  // 配置极型选择位 - 默认双极性
	  // 配置通道(3,4)和温度传感器
	  // 配置增益
	  //| AD7195_CONF_CHAN(AD7195_CH_AIN3P_AIN4M)
	  //| AD7195_CONF_CHAN(AD7195_CH_TEMP_SENSOR)
	  newRegValue = oldRegValue | (1 << 22) 
							| (AD7195_CONF_UNIPOLAR * 0)
							| AD7195_CONF_GAIN(AD7195_CONF_GAIN_128);
	  AD7195_SetRegisterValue(AD7195_REG_CONF, newRegValue, 3, 1);
}


void AD7195_CheckBaseValtage(void)
{ 
		// 配置寄存器的REFDER设置1
	  unsigned long oldRegValue = 0x0;
    unsigned long newRegValue = 0x0;
	  unsigned long temRegValue = 0x0;
		
	
	  oldRegValue = AD7195_GetConfig();
	  
		temRegValue = oldRegValue;
	  // 通道清零
	  temRegValue &= ~(AD7195_CONF_REFDET | AD7195_CONF_BUF | AD7195_CONF_CHOP);
	
		newRegValue = temRegValue | AD7195_CONF_REFDET | AD7195_CONF_BUF;
	
		AD7195_SetRegisterValue(AD7195_REG_CONF, newRegValue, 3, 1);
		// 读取状态寄存器的NOREF是否为1
	  temRegValue = AD7195_GetStatus();
		if((temRegValue & AD7195_STAT_NOREF) == 0)
		{
				Log_Hex(LOG_LVL_DEBUG, "base voltage:", temRegValue);
		}
		else
		{
				Log_Hex(LOG_LVL_ERROR, "no base voltage:", temRegValue);
		}
	  // 恢复寄存器值
	  AD7195_SetRegisterValue(AD7195_REG_CONF, oldRegValue, 3, 1);
}
