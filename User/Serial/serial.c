/****************************************************
 * author: xue
 * version: v1.0.3
 * modify:
 *     1. update DAM data receive and send
 *     2. update cmd send to dma
 *     3. add send lock cmd
 * refrence:
 *     1. https://blog.csdn.net/dddxxxx/article/details/79278967
 ***************************************************/
#include "serial.h"
#include "stm32f10x.h"
#include "serial_buffer_control.h"
#include <stdio.h>
#include <string.h>
#include "cmd_measures.h"

#define BUFFER_SIZE 256

char tMsg[100] = {0} ;
uint8_t tParm = 0;
static uint8_t isUsartInit = 0;
uint8_t TxBuffer1[BUFFER_SIZE];
uint8_t RxBuffer1[BUFFER_SIZE];
uint16_t tWriteCtrl = 0;

void Serial_RCC_Config(void)
{
	  /* DMA clock enable */
		RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
	
	  //RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART1, ENABLE);   //使能时钟
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1 | RCC_APB2Periph_AFIO, ENABLE);   //使能GPIO的时钟
	  //RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO , ENABLE);
	  //RCC_APB1PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
}

void Serial_GPIO_Config(void)
{
	  GPIO_InitTypeDef GPIO_InitStruct;
	
	  GPIO_InitStruct.GPIO_Pin=GPIO_Pin_10;   //配置RX引脚
		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN_FLOATING;   //配置PA3为浮空输入
		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;   //配置PA3速率
		GPIO_Init(GPIOA, &GPIO_InitStruct);   //GPIO初始化函数
	
	  GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9;   //配置TX引脚
		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;   //配置PA2为复用推挽输出
		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;   //配置PA2速率
		GPIO_Init(GPIOA, &GPIO_InitStruct);   //GPIO初始化函数
}

void Serial_NVIC_Config(void)
{
		NVIC_InitTypeDef NVIC_InitStructure;

		/* Configure the NVIC Preemption Priority Bits */  
	  // 
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
		
		/* Enable the USARTy Interrupt */
		NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
}

void Serial_DAM_Config(void)
{
		DMA_InitTypeDef DMA_InitStructure;

		/* USARTy TX DMA1 Channel (triggered by USARTy Tx event) Config */
		DMA_DeInit(DMA1_Channel4);  
		DMA_InitStructure.DMA_PeripheralBaseAddr = 0x40013804;
		DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)TxBuffer1;
		DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralDST;
		DMA_InitStructure.DMA_BufferSize = BUFFER_SIZE;
		DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
		DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
		DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
		DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
		DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
		DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
		DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
		DMA_Init(DMA1_Channel4, &DMA_InitStructure);

		/* USARTy RX DMA1 Channel (triggered by USARTy Rx event) Config */
		DMA_DeInit(DMA1_Channel5);  
		DMA_InitStructure.DMA_PeripheralBaseAddr = 0x40013804;
		DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)RxBuffer1;
		DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
		DMA_InitStructure.DMA_BufferSize = BUFFER_SIZE;
		DMA_Init(DMA1_Channel5, &DMA_InitStructure);
}

void Serial_USART_Init(void)
{
//	  GPIO_InitTypeDef GPIO_InitStruct;   //定义GPIO结构体变量
//		USART_InitTypeDef USART_InitStruct;   //定义串口结构体变量
//		
//		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_USART1,ENABLE);   //使能GPIOC的时钟
//		
//		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;   //配置TX引脚
//		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;   //配置PA9为复用推挽输出
//		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;   //配置PA9速率
//		GPIO_Init(GPIOA,&GPIO_InitStruct);   //GPIO初始化函数
//		
//		GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10;   //配置RX引脚
//		GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;   //配置PA10为浮空输入
//		GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;   //配置PA10速率
//		GPIO_Init(GPIOA,&GPIO_InitStruct);   //GPIO初始化函数
//		
//		
//		USART_InitStruct.USART_Mode = USART_Mode_Tx|USART_Mode_Rx;   //发送接收模式
//		USART_InitStruct.USART_Parity = USART_Parity_No;   //无奇偶校验
//		USART_InitStruct.USART_BaudRate = ulBaudRate;   //波特率
//		USART_InitStruct.USART_StopBits = USART_StopBits_1;   //停止位1位
//		USART_InitStruct.USART_WordLength = USART_WordLength_8b;   //字长8位
//		USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;   //无硬件数据流控制
//		USART_Init(USART1,&USART_InitStruct);   //串口初始化函数
//		
//		USART_Cmd(USART1, ENABLE);   //使能USART1
		uint32_t baudRate = 9600;
		
		Serial_Buff_Init();
			
		Serial_RCC_Config();
		
		Serial_GPIO_Config();
		
		Serial_DAM_Config();
		
		Serial_NVIC_Config();
		
		USART_InitTypeDef USART_InitStruct;   //定义串口结构体变量
		USART_InitStruct.USART_Mode=USART_Mode_Tx | USART_Mode_Rx;   //发送接收模式
		
//		USART_InitStruct.USART_BaudRate = 9600;
		switch(Cmd_Get_MB())
		{
			case 0:
			{
				baudRate = 1200;
				break;
			}
			case 1:
			{
				baudRate = 2400;
				break;
			}
			case 2:
			{
				baudRate = 4800;
				break;
			}
			case 3:
			{
				baudRate = 9600;
				break;
			}
			case 4:
			{
				baudRate = 19200;
				break;
			}
			case 5:
			{
				baudRate = 38400;
				break;
			}
			case 6:
			{
				baudRate = 57600;
				break;
			}
			case 7:
			{
				baudRate = 115200;
				break;
			}
			case 8:
			{
				baudRate = 230400;
				break;
			}
		}
		// baudRate = 512000;
    USART_InitStruct.USART_BaudRate = baudRate;   //波特率
		switch(Cmd_Get_MF())
		{
			case 0:
				{
					USART_InitStruct.USART_WordLength = USART_WordLength_9b;
					USART_InitStruct.USART_Parity = USART_Parity_Even; // 偶校验
					USART_InitStruct.USART_StopBits = USART_StopBits_1; // 1
					break;
				}
			case 1:
				{
					USART_InitStruct.USART_WordLength = USART_WordLength_9b;
					USART_InitStruct.USART_Parity = USART_Parity_Odd; // odd parity
					USART_InitStruct.USART_StopBits = USART_StopBits_1; // 1
					break;
				}
			case 2:
				{
					USART_InitStruct.USART_WordLength = USART_WordLength_8b;
					USART_InitStruct.USART_Parity = USART_Parity_No; // 校验
					USART_InitStruct.USART_StopBits = USART_StopBits_1; // 1
					break;
				}
			case 3:
				{
					USART_InitStruct.USART_WordLength = USART_WordLength_8b;
					USART_InitStruct.USART_Parity = USART_Parity_No; // no校验
					USART_InitStruct.USART_StopBits = USART_StopBits_2; // 1
					break;
				}
			default:
				{
					USART_InitStruct.USART_WordLength = USART_WordLength_9b;
					USART_InitStruct.USART_Parity = USART_Parity_Even; // 偶校验
					USART_InitStruct.USART_StopBits = USART_StopBits_1; // 1
					break;
				}
		}
//    USART_InitStruct.USART_Parity=USART_Parity_Odd;   //无奇偶校验
//		USART_InitStruct.USART_StopBits=USART_StopBits_1;   //停止位1位
//		USART_InitStruct.USART_WordLength=USART_WordLength_8b;   //字长8位
		USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;   //无硬件数据流控制
		USART_Init(USART1, &USART_InitStruct);   //串口初始化函数
		
		
		/* Enable USARTy TX DMA1 Channel */
    DMA_Cmd(DMA1_Channel4, ENABLE);
    /* Enable USARTy RX DMA1 Channel */
    DMA_Cmd(DMA1_Channel5, ENABLE);
		
		/* 可能 USART1 接收中断  */
		// USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
		/* 可能USART2 发送中断 */
    // USART_ITConfig(USART1, USART_IT_TXE, ENABLE);
		
		
    USART_ITConfig(USART1, USART_IT_TC, ENABLE);// send interrupt
		USART_ClearFlag(USART1, USART_FLAG_TC);
		USART_ITConfig(USART1, USART_IT_IDLE, ENABLE); // idle interupt when receive data
		
        
    USART_DMACmd(USART1, USART_DMAReq_Rx | USART_DMAReq_Tx, ENABLE);
    
		USART_Cmd(USART1,ENABLE);   //使能USART2
        
		/* Enable USARTy DMA Rx and TX request */
		isUsartInit = 1;
}

uint8_t Uart_Send_Data(void* buffer, uint8_t size)
{
		if(!size)
		{
			return 0;
		}
		while (DMA_GetCurrDataCounter(DMA1_Channel4));
		if(buffer)
		{
			memcpy(TxBuffer1, buffer, size);
		}
		DMA_Cmd(DMA1_Channel4, DISABLE);
		DMA1_Channel4->CNDTR = size;
		DMA_Cmd(DMA1_Channel4, ENABLE);
		return size;
}

void Serial_Send_Data(uint8_t *data, uint8_t length)
{
//	  uint8_t index = length;
//	  while(index > 0)
//		{
//				USART_SendData(USART1, *data);   //发送一字节数据
//				while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);   //等待发送完成
//				data++;
//				index--;
//		}
	  Uart_Send_Data(data, length);
}

void Serial_Send_String(char* str)
{
//	while(*str != '\0')
//	{
//		Serial_Send_Char(*str);
//		str++;
//	}
	Uart_Send_Data(str, strlen(str));
}

void Serial_Send_Char(char str)
{
	USART_SendData(USART1, str);   //发送一字节数据
	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)   //等待发送完成
	{}
}

void Serial_Send_Cmd(Cmd_Contentdpe_t msg)
{
	// send addr
//	Serial_Send_String(msg.addr);
//	
//	// send blank
//	Serial_Send_Char(' ');
//	
//	// send name
//	Serial_Send_String(msg.name);
//	
//	// send params
//	tParm = 0;
//	while (tParm < msg.paramCount)
//	{
//		// send blank
//		Serial_Send_Char(' ');
//		Serial_Send_String(msg.param[tParm]);
//		tParm++;
//	}
//	Serial_Send_Char('\r');
//	Serial_Send_Char('\n');
	memset(tMsg, 0, sizeof(tMsg));

	strcat(tMsg, msg.addr);
	strcat(tMsg, " ");
	strcat(tMsg, msg.name);
	
	tParm = 0;
	while (tParm < msg.paramCount)
	{
		strcat(tMsg, " ");
		strcat(tMsg, msg.param[tParm]);
		tParm++;
	}
	strcat(tMsg, "\r\n");
	
	Uart_Send_Data(tMsg, strlen(tMsg));
//	
//	printf("%s\r\n", tMsg);
}

void Serial_Send_OkCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "OK";
	cmdContent.paramCount = 1;
	Serial_Send_Cmd(cmdContent);
}

uint8_t Serial_Send_LockCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "LOCK_PAR";
	cmdContent.paramCount = 1;
	Serial_Send_Cmd(cmdContent);
	return 1;
}

void Serial_Send_ParaErrorCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "ERR";
	cmdContent.param[1] = "PAR";
	cmdContent.paramCount = 2;
	Serial_Send_Cmd(cmdContent);
}

void Serial_Send_UnknowErrorCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "ERR";
	cmdContent.param[1] = "UND";
	cmdContent.paramCount = 2;
	Serial_Send_Cmd(cmdContent);
}

uint8_t Serial_IsInit(void)
{
	return isUsartInit;
}

void Usart_ReceiveData(uint16_t length)
{
	 //Uart_Send_Data(RxBuffer1, );
	 tWriteCtrl = 0;
	 while(tWriteCtrl < length)
	 {
		 Serial_Write(RxBuffer1[tWriteCtrl]);
		 tWriteCtrl++;
	 }
}

uint16_t Get_Receive_Buffer_Size(void)
{
	  return BUFFER_SIZE;
}
