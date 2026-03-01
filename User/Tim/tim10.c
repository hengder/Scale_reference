#include "tim10.h"
#include "stm32f10x.h"

uint16_t PrescalerValue = 0;

void Tim10_RCC_Config(void)
{
	  // TIM3 clock enable
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); 
}

void Tim10_NVIC_Configuration(void)
{
		NVIC_InitTypeDef NVIC_InitStructure;

		/* Enable the TIM3 global Interrupt */
		NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	  
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	  
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	  
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

		NVIC_Init(&NVIC_InitStructure);
}

void Tim10_Init(uint16_t tcon, uint16_t psc)
{
	  Tim10_RCC_Config();
	
		Tim10_NVIC_Configuration();
	
	  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	
	  // 定时器周期
	  TIM_TimeBaseStructure.TIM_Period = tcon;
	  // 定时器分频器
		TIM_TimeBaseStructure.TIM_Prescaler = psc;
	  // 时钟分频
		TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	  // 计数模式
		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
		// Tout = ((per)*(psc+1))/Tclk
		// tcon = 1000 psc = 35999
		// Tclk = TIM_CKD_DIV1 = 72
		TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
	
	  TIM_ClearITPendingBit(TIM3,TIM_IT_Update);
	  TIM_ITConfig(TIM3, TIM_IT_Update,ENABLE);
	
	  TIM_Cmd(TIM3, ENABLE);
}

void Tim10_Enable(void)
{
    TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	  TIM_ITConfig(TIM3, TIM_IT_Update,ENABLE);
}

void Tim10_Disable(void)
{
}

void Tim10_Reset(void)
{
	  if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}
