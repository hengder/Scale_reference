#include "tim.h"
#include "stm32f10x.h"

void Tim_RCC_Config(void)
{
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);  //定时器中断
}

/*
 * 配置中断
 */
void Tim_NVIC_Configuration(void)
{
		NVIC_InitTypeDef NVIC_InitStructure;

		/* Enable the TIM2 global Interrupt */
	  // 选择中断通道
		NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	  // 抢占式优先级别值
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	  // 响应式中断优先级别值
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	  // 中断使能值
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

		NVIC_Init(&NVIC_InitStructure);
}

void Tim_Init(uint16_t tcon, uint16_t psc)
{
	  Tim_RCC_Config();
	
	  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	
	  // 定时器重装载值
	  TIM_TimeBaseStructure.TIM_Period = tcon;
	  // 时钟预分频
		TIM_TimeBaseStructure.TIM_Prescaler = psc;
	  // 时钟分频
		TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	  // 向上计数模式
		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
		// 初始化定时器的值
		TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
	
	  Tim_NVIC_Configuration();
	
	  TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	  TIM_ITConfig(TIM2, TIM_IT_Update,ENABLE);
	
	  TIM_Cmd(TIM2, ENABLE);
}

void Tim_Enable(void)
{
	  /*预先清除所有中断位*/
    TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	  TIM_ITConfig(TIM2, TIM_IT_Update,ENABLE);
}

void Tim_Disable(void)
{
}

void Tim_Reset(void)
{
	  if (TIM_GetITStatus(TIM2,TIM_IT_Update) != RESET)
    {
       TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
    }
}
