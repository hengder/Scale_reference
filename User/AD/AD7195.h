#ifndef __AD7195_H__
#define __AD7195_H__

/******************************************************************************/
/***************************** Include Files **********************************/
/******************************************************************************/
#include "stdint.h"
/******************************************************************************/
/******************************** AD7195 **************************************/
/******************************************************************************/

/* SPI slave device ID */
#define AD7195_SLAVE_ID         1

/* AD7195 GPIO */
//#define AD7195_RDY_STATE       GPIO1_STATE

/* AD7195 Register Map */
#define AD7195_REG_COMM         0 // Communications Register (WO, 8-bit) 
// 通信寄存器,对所有寄存器的通信必须先在给寄存器写入选定的寄存器和操作方式
#define AD7195_REG_STAT         0 // Status Register         (RO, 8-bit) 
// 状态寄存器，用于访问ADC状态
#define AD7195_REG_MODE         1 // Mode Register           (RW, 24-bit 
// 模式寄存器，用于选择工作模式、输出数据速率及时钟源
#define AD7195_REG_CONF         2 // Configuration Register  (RW, 24-bit)
// 配置寄存器，用于配置ADC的单极性或双极性模式、使能或禁用缓冲器、使能或禁用激励电流、选择增益、选择模拟输入通道
#define AD7195_REG_DATA         3 // Data Register           (RO, 24/32-bit)
// 数据寄存器，存储ADC的转换结果
#define AD7195_REG_ID           4 // ID Register             (RO, 8-bit) 
// ID寄存器，存储AD7195的识别号
#define AD7195_REG_GPOCON       5 // GPOCON Register         (RW, 8-bit)
// GPOCON寄存器，用于使能通用数字输出
#define AD7195_REG_OFFSET       6 // Offset Register         (RW, 24-bit 
// 失调寄存器，保存ADC的失调校准系数
#define AD7195_REG_FULLSCALE    7 // Full-Scale Register     (RW, 24-bit)
// 满量程寄存器，保存ADC的满量程校准系数

/* Communications Register Bit Designations (AD7195_REG_COMM)
   通信寄存器的位定义
 */
#define AD7195_COMM_WEN         (1 << 7)           // Write Enable. 写入使能
#define AD7195_COMM_WRITE       (0 << 6)           // Write Operation.写操作
#define AD7195_COMM_READ        (1 << 6)           // Read Operation. 读操作
#define AD7195_COMM_ADDR(x)     (((x) & 0x7) << 3) // Register Address. 寄存器地址
#define AD7195_COMM_CREAD       (1 << 2)           // Continuous Read of Data Register.连续读取数据寄存器

/* Status Register Bit Designations (AD7195_REG_STAT) 
 * 状态寄存器的位定义
 */
#define AD7195_STAT_RDY         (1 << 7) // Ready.
#define AD7195_STAT_ERR         (1 << 6) // ADC error bit.
#define AD7195_STAT_NOREF       (1 << 5) // Error no external reference. 
#define AD7195_STAT_PARITY      (1 << 4) // Parity check of the data register. 
#define AD7195_STAT_CH2         (1 << 2) // Channel 2. 
#define AD7195_STAT_CH1         (1 << 1) // Channel 1. 
#define AD7195_STAT_CH0         (1 << 0) // Channel 0. 

/* Mode Register Bit Designations (AD7195_REG_MODE)
 * 模式寄存器的位定义
 */
#define AD7195_MODE_SEL(x)      (((x) & 0x7) << 21) // Operation Mode Select.
#define AD7195_MODE_DAT_STA     (1 << 20)           // Status Register transmission.
#define AD7195_MODE_CLKSRC(x)   (((x) & 0x3) << 18)  // Clock Source Select.
#define AD7195_MODE_SINC3       (1 << 15)           // SINC3 Filter Select.
#define AD7195_MODE_ENPAR       (1 << 13)           // Parity Enable.
#define AD7195_MODE_SCYCLE      (1 << 11)           // Single cycle conversion.
#define AD7195_MODE_REJ60       (1 << 10)           // 50/60Hz notch filter.
#define AD7195_MODE_RATE(x)     ((x) & 0x3FF)       // Filter Update Rate Select.

/* Mode Register: AD7195_MODE_SEL(x) options */
/* 工作模式 */
#define AD7195_MODE_CONT                0 // Continuous Conversion Mode.
#define AD7195_MODE_SINGLE              1 // Single Conversion Mode.
#define AD7195_MODE_IDLE                2 // Idle Mode.
#define AD7195_MODE_PWRDN               3 // Power-Down Mode.
#define AD7195_MODE_CAL_INT_ZERO        4 // Internal Zero-Scale Calibration.
#define AD7195_MODE_CAL_INT_FULL        5 // Internal Full-Scale Calibration.
#define AD7195_MODE_CAL_SYS_ZERO        6 // System Zero-Scale Calibration.
#define AD7195_MODE_CAL_SYS_FULL        7 // System Full-Scale Calibration.

/* Mode Register: AD7195_MODE_CLKSRC(x) options */
#define AD7195_CLK_EXT_MCLK1_2          0 // External crystal. The external crystal
                                          // is connected from MCLK1 to MCLK2.
#define AD7195_CLK_EXT_MCLK2            1 // External Clock applied to MCLK2 
#define AD7195_CLK_INT                  2 // Internal 4.92 MHz clock. 
                                          // Pin MCLK2 is tristated.
#define AD7195_CLK_INT_CO               3 // Internal 4.92 MHz clock. The internal
                                          // clock is available on MCLK2.

/* Configuration Register Bit Designations (AD7195_REG_CONF) */
/* 配置寄存器 */
#define AD7195_CONF_CHOP        (1 << 23)            // CHOP enable.
#define AD7195_CONF_ACX         (1 << 22) 
#define AD7195_CONF_REFSEL      (1 << 20)            // REFIN1/REFIN2 Reference Select.
#define AD7195_CONF_CHAN(x)     (((x) & 0xFF) << 8)  // Channel select.
// 将使能信号路径中的500 nA电流源
#define AD7195_CONF_BURN        (1 << 7)             // Burnout current enable.
// 使能信号路径中的500 nA电流源
#define AD7195_CONF_REFDET      (1 << 6)             // Reference detect enable.
#define AD7195_CONF_BUF         (1 << 4)             // Buffered Mode Enable.
#define AD7195_CONF_UNIPOLAR    (1 << 3)             // Unipolar/Bipolar Enable.
#define AD7195_CONF_GAIN(x)     ((x) & 0x7)          // Gain Select.

/* Configuration Register: AD7195_CONF_CHAN(x) options 
 * 配置寄存器
 * 通道定义
 */
#define AD7195_CH_AIN1P_AIN2M      0 // AIN1(+) - AIN2(-)       
#define AD7195_CH_AIN3P_AIN4M      1 // AIN3(+) - AIN4(-)       
#define AD7195_CH_TEMP_SENSOR      2 // Temperature sensor       
#define AD7195_CH_AIN2P_AIN2M      3 // AIN2(+) - AIN2(-)       
#define AD7195_CH_AIN1P_AINCOM     4 // AIN1(+) - AINCOM       
#define AD7195_CH_AIN2P_AINCOM     5 // AIN2(+) - AINCOM       
#define AD7195_CH_AIN3P_AINCOM     6 // AIN3(+) - AINCOM       
#define AD7195_CH_AIN4P_AINCOM     7 // AIN4(+) - AINCOM

/* Configuration Register: AD7195_CONF_GAIN(x) options */
//                                             ADC Input Range (5 V Reference)
// 增益定义，支持1,8,16,32,64,128[最大5V]
#define AD7195_CONF_GAIN_1		0 // Gain 1    +-5 V
#define AD7195_CONF_GAIN_8		3 // Gain 8    +-625 mV
#define AD7195_CONF_GAIN_16		4 // Gain 16   +-312.5 mV
#define AD7195_CONF_GAIN_32		5 // Gain 32   +-156.2 mV
#define AD7195_CONF_GAIN_64		6 // Gain 64   +-78.125 mV
#define AD7195_CONF_GAIN_128	7 // Gain 128  +-39.06 mV

/* ID Register Bit Designations (AD7195_REG_ID) */
#define ID_AD7195               0x6
#define AD7195_ID_MASK          0x0F

/* GPOCON Register Bit Designations (AD7195_REG_GPOCON) */
#define AD7195_GPOCON_BPDSW     (1 << 6) // Bridge power-down switch enable
#define AD7195_GPOCON_GP32EN    (1 << 5) // Digital Output P3 and P2 enable
#define AD7195_GPOCON_GP10EN    (1 << 4) // Digital Output P1 and P0 enable
#define AD7195_GPOCON_P3DAT     (1 << 3) // P3 state
#define AD7195_GPOCON_P2DAT     (1 << 2) // P2 state
#define AD7195_GPOCON_P1DAT     (1 << 1) // P1 state
#define AD7195_GPOCON_P0DAT     (1 << 0) // P0 state

/******************************************************************************/
/*********************** Functions Declarations *******************************/
/******************************************************************************/

/*! Writes data into a register. 
 * 将数据写入寄存器
 * registerAddress：寄存器地址（头文件有宏定义）
 * registerValue: 写入寄存器的值
 * bytesNumber：写入的字节数
 * modifyCS：是否允许芯片选择更改
 */
void AD7195_SetRegisterValue(unsigned char registerAddress,
                             unsigned long registerValue,
                             unsigned char bytesNumber,
                             unsigned char modifyCS);

/*! Reads the value of a register. 
 * 读取寄存器的值
 * registerAddress：寄存器地址（头文件有宏定义）
 * bytesNumber：读取的字节数
 * modifyCS：是否允许芯片选择更改
 */
unsigned long AD7195_GetRegisterValue(unsigned char registerAddress,
                                      unsigned char bytesNumber,
                                      unsigned char modifyCS);

/*! Checks if the AD7139 part is present. 
 * AD初始化
 */
unsigned char AD7195_Init(void);

/*! Resets the device. 
 * 重置AD
 */
void AD7195_Reset(void);

/*! Set device to idle or power-down. 
 * 设置AD电源模式
 */
void AD7195_SetPower(unsigned char pwrMode);

/*! Waits for RDY pin to go low. 
 * 等待转换完成标记位
 */
void AD7195_WaitRdyGoLow(void);

/*! Selects the channel to be enabled. 
 * 选择通道使能
 */
void AD7195_ChannelSelect(unsigned short channel);

/*! Performs the given calibration to the specified channel. 
 * 通道标定
 */
void AD7195_Calibrate(unsigned char mode, unsigned char channel);

/*! Selects the polarity of the conversion and the ADC input range. */
void AD7195_RangeSetup(unsigned char polarity, unsigned char range, unsigned char acx);

/*! Returns the result of a single conversion. 
 * 采集AD转换后数据
 */
unsigned long AD7195_SingleConversion(void);

/*! Returns the average of several conversion results. 
 * 多次读取求平均值
 */
unsigned long AD7195_ContinuousReadAvg(unsigned char sampleNumber);

/*! Read data from temperature sensor and converts it to Celsius degrees. 
 * 读取温度
 */
unsigned long AD7195_TemperatureRead(void);

unsigned long AD7195_GetID(void);

unsigned long AD7195_GetMode(void);

unsigned long AD7195_GetConfig(void);

unsigned long AD7195_GetStatus(void);

unsigned long AD7195_GetGPOCON(void);

unsigned long AD7195_GetOffset(void);

unsigned long AD7195_GetFullScale(void);

void AD7195_StartBPDSW(void);

void AD7195_Config_Init(void);

void AD7195_CheckBaseValtage(void);

#endif /* __AD7195_H__ */
