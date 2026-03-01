#include "serial_buffer_control.h"
#include "ringbuffer.h"
//#include "serial.h"
//#include "stm32f10x.h"
#include "stdio.h"
#include "ascii_pro.h"
#include "log_usart.h"

#define BUFFER_LEN  100

RingBuffer_u8  m_Serial_RX_RingBuff;
uint8_t m_Serial_RX_Buff[BUFFER_LEN];
uint8_t m_Serial_RX_Cmd[BUFFER_LEN];

uint16_t flagEnd2Pos = 0;
uint16_t flagEnd1Pos = 0;

static uint8_t clearInterval = 0;

uint8_t Serial_Buff_Init(void)
{
	Rb_Init_u8(&m_Serial_RX_RingBuff, m_Serial_RX_Buff, sizeof(m_Serial_RX_Buff));
	return 1;
}

void Serial_Buff_Flush(void)
{
	Rb_Clear_u8(&m_Serial_RX_RingBuff);
}

uint8_t Serial_Buff_Avaiable(void)
{
	/*如果数据包buffer里面溢出了，则清零，重新计数*/
	if (m_Serial_RX_RingBuff.flagOverflow == 1)
	{
		Serial_Buff_Flush();
	}
	return !Rb_IsEmpty_u8(&m_Serial_RX_RingBuff);
}

uint8_t Serial_Read(void)
{
	return Rb_Pop_u8(&m_Serial_RX_RingBuff);
}

void Serial_Write(uint8_t data)
{
	clearInterval = 0;
	uint8_t cmdIndex = 0;
	Rb_Push_u8(&m_Serial_RX_RingBuff, data);
	// USART_SendData(USART1, data); 
	// while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
    // 判读结束标记1
	if (data == 0x0D)
	{
		flagEnd1Pos = Rb_GetCount_u8(&m_Serial_RX_RingBuff);
		//			  USART_SendData(USART1, flagEnd1Pos); 
		//		while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
	}
	// 判断结束标记2
	if (data == 0x0A)
	{
		flagEnd2Pos = Rb_GetCount_u8(&m_Serial_RX_RingBuff);
		// USART_SendData(USART1, flagEnd2Pos); 
		// while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
						// 判断结束标记是否正确
		if ((flagEnd2Pos - flagEnd1Pos) == 1)
		{
			flagEnd1Pos = 0;
			flagEnd2Pos = 0;
			// 将接收缓存复制到命令缓存
			while (Rb_IsEmpty_u8(&m_Serial_RX_RingBuff) == 0)
			{
				//							USART_SendData(USART1, Rb_Pop(&m_Serial_RX_RingBuff)); 
				//								while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
				m_Serial_RX_Cmd[cmdIndex] = Rb_Pop_u8(&m_Serial_RX_RingBuff);
				cmdIndex++;
			}
			// 去除\r\n
			cmdIndex = cmdIndex - 2;
			m_Serial_RX_Cmd[cmdIndex] = '\0';
			//					  while(Rb_IsEmpty(&m_Serial_RX_RingBuff) == 0)
			//						{
			//								USART_SendData(USART1, Rb_Pop(&m_Serial_RX_RingBuff)); 
			//								while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
			//						}
			//Log_Str(LOG_LVL_DEBUG, "handler cmd:");
			// 进行命令处理
			Ascii_Handler_Cmd(&m_Serial_RX_Cmd, flagEnd2Pos);
			// 清除接收缓存
			Rb_Clear_u8(&m_Serial_RX_RingBuff);
		}
	}
}

void Serial_Interval_Inc(void)
{
	clearInterval++;
	if(clearInterval == 10)
	{
		Rb_Clear_u8(&m_Serial_RX_RingBuff);
		clearInterval = 0;
	}
}
