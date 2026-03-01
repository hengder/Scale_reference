/**
  ******************************************************************************
  * @file    Project/STM32F10x_StdPeriph_Template/stm32f10x_it.c 
  * @author  MCD Application Team
  * @version V3.5.0
  * @date    08-April-2011
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  * @attention
  *
  * THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
  * WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE
  * TIME. AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY
  * DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING
  * FROM THE CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE
  * CODING INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2011 STMicroelectronics</center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x_it.h"

#include "led.h"
#include "ad7195.h"
#include "log_usart.h"
#include "cmd_getvalues.h"
#include "serial.h"
#include "serial_buffer_control.h"

static uint32_t intervalTime = 0;
uint8_t usartDmaT;

/** @addtogroup STM32F10x_StdPeriph_Template
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M3 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                 STM32F10x Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_stm32f10x_xx.s).                                            */
/******************************************************************************/

/**
  * @brief  3.2 This function handles USART2 interrupt request.
  * @param  None
  * @retval None
  */
void USART1_IRQHandler(void)
{
		if(USART_GetITStatus(USART1,USART_IT_IDLE)!= RESET)
		{
			  usartDmaT = USART1->SR;//先读SR，然后读DR才能清除
			  usartDmaT = USART1->DR;
			  usartDmaT = usartDmaT;
			  Usart_ReceiveData(Get_Receive_Buffer_Size() - DMA1_Channel5->CNDTR); // 总的buf长度减去剩余buf长度，得到接收到数据的长度
			  DMA_Cmd(DMA1_Channel5, DISABLE); // 关闭DMA
				DMA1_Channel5->CNDTR = Get_Receive_Buffer_Size();          // 清除数据长度
			  DMA_Cmd(DMA1_Channel5, ENABLE);
				USART_ClearITPendingBit(USART1, USART_IT_IDLE);
		}
//		if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) //中断产生 
//		{
			  // USART_ClearITPendingBit(USART1, USART_IT_RXNE); //清除中断标志
//				if(LED_Status() == 0)
//				{
//						LED_On();
//				}
//				else
//				{
//						LED_Off();
//				}
				//USART_ReceiveData(USART1);
//			  Serial_Write(USART_ReceiveData(USART1));     //接收串口1数据到buff缓冲区
//				USART_SendData(USART1, USART_ReceiveData(USART1)); 
//								while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) == RESET);
//		}
		
//		if(USART_GetITStatus(USART1, USART_IT_TXE) != RESET)                   //这段是为了避免STM32 USART 第一个字节发不出去的BUG 
//		{ 
//			  USART_ITConfig(USART1, USART_IT_TXE, DISABLE);					     //禁止发缓冲器空中断， 
//		}	
	
	 if(USART_GetITStatus(USART1,USART_IT_TC)!= RESET) // 全部数据发送完成，产生该标记  
	 {
			USART_ClearITPendingBit(USART1, USART_IT_TC);   // 清除完成标记
			DMA_Cmd(DMA1_Channel4, DISABLE); // 关闭DMA
			DMA1_Channel4->CNDTR=0;          // 清除数据长度
		}
}

void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) //检查 TIM2 更新中断发生与否
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update ); //清除 TIM2 更新中断标志
 	 	/*
		每1s一次。	
		这里可以编写功能程序
		*/
//		if(LED_Status() == 0)
//		{
//			  LED_On();
//		}
//		else
//		{
//			  LED_Off();
//		}
		Serial_Interval_Inc();
	} 
}

void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) //检查 TIM5 更新中断发生与否
	{
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update ); //清除 TIM5 更新中断标志
		intervalTime++;
		if(TimeDataSendHandle(intervalTime) == 1)
		{
			intervalTime = 0;
		}
	}
}

/**
  * @brief  This function handles PPP interrupt request.
  * @param  None
  * @retval None
  */
/*void PPP_IRQHandler(void)
{
}*/

/**
  * @}
  */ 


/******************* (C) COPYRIGHT 2011 STMicroelectronics *****END OF FILE****/
