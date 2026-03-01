#include "ad_spi.h"
#include "stm32f10x.h"
#include "log_usart.h"
#include "stdio.h"

#define DummyByte 0xFF
//#define FLASH_ERROR(fmt,arg...)          printf("<<-FLASH-ERROR->> "fmt"\n",##arg)

uint32_t SPITimeout;

// https://blog.csdn.net/m0_37806112/article/details/83445347?utm_medium=distribute.pc_relevant.none-task-blog-baidujs_title-0&spm=1001.2101.3001.4242
// http://www.elecfans.com/emb/app/20171114579123.html
// https://github.com/foxclever/ExPeriphDriver
// https://blog.csdn.net/weixin_44553619/article/details/110954608?utm_medium=distribute.pc_relevant.none-task-blog-2%7Edefault%7EBlogCommendFromMachineLearnPai2%7Edefault-5.control&depth_1-utm_source=distribute.pc_relevant.none-task-blog-2%7Edefault%7EBlogCommendFromMachineLearnPai2%7Edefault-5.control
// https://blog.csdn.net/yangyongqiang1101/article/details/52564000?utm_medium=distribute.pc_relevant_download.none-task-blog-2~default~BlogCommendFromBaidu~default-5.nonecase&depth_1-utm_source=distribute.pc_relevant_download.none-task-blog-2~default~BlogCommendFromBaidu~default-5.nonecas
void AD_SPI_GPIOConfig(void)
{
	  GPIO_InitTypeDef GPIO_InitStructure;
	
	  /* 配置SPI的 CS引脚，普通IO即可 */
	  // //选择管脚，是你想用到的管脚  
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
	  // //选择速度 可选2M  10M  50M
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	  // //输入输出的8种模式，这要根据外电路和作用选择 
	  // https://blog.csdn.net/asdfg1075511750/article/details/79721878
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 配置SPI的 SCK引脚*/
	  /* Master: SCK, MOSI 配置GPIO_Mode_AF_PP */
	  /* Slave: SCK, MOSI 配置GPIO_Mode_IN_FLOATING*/
	  /* Master: MISO: GPIO_Mode_IN_FLOATING */
	  /* Slave: MISO: GPIO_Mode_AF_PP*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	  // GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    

    /* 配置SPI的 MOSI引脚*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
		GPIO_Init(GPIOA, &GPIO_InitStructure);
		
		/* 配置SPI的 MISO引脚*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	  //GPIO_SetBits(GPIOB, GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7); 
}

/*
 * 使能相关时钟
 */
void AD_SPI_RCCConfig(void)
{
	  /* 使能SPI时钟 */
	  /* APB2的最高时钟为72MHz */
	  /*  RCC_APB2PeriphClockCmd高速 */
	  /*  RCC_APB1PeriphClockCmd低速*/
	  /* APB1负责DA，USB，SPI，I2C，CAN，串口2345，普通TIM*/
	  /* APB2负责AD，I/O，高级TIM，串口1*/
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

    /* 使能SPI引脚相关的时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
}

void AD_SPI_Init(void)
{
		AD_SPI_RCCConfig();
		
		AD_SPI_GPIOConfig();
		
	  SPI_InitTypeDef  SPI_InitStructure;
	  
		/* 停止信号 AD7195: CS引脚高电平*/
    SPI_AD_CS_HIGH();
    // https://zhuanlan.zhihu.com/p/32969883
    /* SPI 模式配置 */
    // FLASH芯片 支持SPI模式0及模式3，据此设置CPOL CPHA         确定AD7195怎么配置？  及分频
	  // SPI_Direction_2Lines_FullDuplex
    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;//全双工
    // 主从模式设置
	  // Slave 主机
	  // Master 从机
	  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;  
  	// 数据帧长度选择，8位或16位
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;                 //数据帧8位
    // 时钟极性，（空闲态的电平）
	  SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;                       //时钟极性（空闲时的电平） 根据手册为高
    // 时钟相位，串行时钟第一个跳变沿采样数据，或第二个跳变沿~~SPI_CPHA_2Edge
	  SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;                      //时钟在第二个跳变沿触发   根据手册时序 
    // NSS信号由硬件控制还是软件控制
		SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;                         //软件控制
	  /* AD时钟为每秒18MHz */
	  /* 72 / 4 = 18MHz */
	  /* 72 / 128 = 562500Hz */
		/* 72 / 8 = 9*/
		/* 72 / 16 = 4.5*/ 
		/* 72 / 32 = 2.25*/
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_32;//4分频
    // 数据传输顺序，MSB在前或LSB在前
		SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;                        //先读高位
    // 是用来设置CRC校验多项式，提高通信可靠性，大于1即可
		SPI_InitStructure.SPI_CRCPolynomial = 7;                          //CRC校验 
    SPI_Init(SPI1, &SPI_InitStructure);
    /* 使能 SPI  */
    SPI_Cmd(SPI1 , ENABLE);
}

static  uint16_t SPI_TIMEOUT_UserCallback(uint8_t errorCode)
{
    /* 等待超时后的处理,输出错误信息 */
    // FLASH_ERROR("SPI 等待超时!errorCode = %d",errorCode);
	  Log_Ul(LOG_LVL_ERROR, "SPI 等待超时!", errorCode);
    return 0;
}

unsigned char AD_SPI_SendByte(unsigned char data)
{
		SPITimeout = 0X1000;
	  unsigned char rece;
//	  Log_Hex(LOG_LVL_DEBUG, "AD7195 send:", data);
		/* 等待发送缓冲区为空，TXE事件 */
    while (SPI_I2S_GetFlagStatus(SPI1 , SPI_I2S_FLAG_TXE) == RESET)
		{
				if((SPITimeout--) == 0) 
				{
					return SPI_TIMEOUT_UserCallback(0);
				}
		}
	
		/* 写入数据寄存器，把要写入的数据写入发送缓冲区 */
    SPI_I2S_SendData(SPI1, data);
	
		// 等待接收数据
		/* 等待接收缓冲区非空，RXNE事件 */
		while (SPI_I2S_GetFlagStatus(SPI1 , SPI_I2S_FLAG_RXNE) == RESET)
		{
				if((SPITimeout--) == 0) 
				{
					return SPI_TIMEOUT_UserCallback(0);
				}
		}
	
		/* 读取数据寄存器，获取接收缓冲区数据 */
	  rece = SPI_I2S_ReceiveData(SPI1);
//	  Log_Hex(LOG_LVL_DEBUG, "AD7195 receive:", rece);
    return rece;
}

unsigned char AD_SPI_Write(unsigned char slaveDeviceId,
                unsigned char* data,
                unsigned char bytesNumber)
{
	  if(slaveDeviceId == 1)
		{
			  SPI_AD_CS_LOW();
		}
		unsigned char index = 0;
		for(index = 0; index < bytesNumber; index++)
		{
			  AD_SPI_SendByte(data[index]);
		}
		if(slaveDeviceId == 1)
		{
			  SPI_AD_CS_HIGH();
		}
		return index;
}

unsigned char AD_SPI_Read(unsigned char slaveDeviceId,
                       unsigned char* data,
                       unsigned char bytesNumber)
{
    unsigned char index = 0;
	  if(slaveDeviceId == 1)
		{
			  SPI_AD_CS_LOW();
		}
    for(index = 0; index < bytesNumber; index++)
    {
        data[index] = AD_SPI_SendByte(data[index]);
    }
		if(slaveDeviceId == 1)
		{
			  SPI_AD_CS_HIGH();
		}
		return index;
}
