/****************************************************
 * author: xue
 * version: v1.0.1
 * modify:
 *     1. update delay timer error
 * refrence:
 *     1. https://blog.csdn.net/luodonghuan1/article/details/46573501
 ***************************************************/
#include "delay.h"
#include "misc.h"

// uint8_t 8bit 256
static uint8_t   D_us=0;		//微妙系数
static uint16_t  D_ms=0;		//毫秒系数
static u8 isDelayInit = 0;

/* 初始化延时 */
void Delay_Init(void)
{
	// 防止重复初始化
	if(isDelayInit == 0)
	{
		// SYSTICK is HCLK1/8
		// 72 MHz / 8 = 9 MHz
		SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
		
		// us = 72 MHz / 8 000 000
		// uint8_t if / exist type converter
		// D_us = SystemCoreClock / 8000000;
		D_us = 9;
		D_ms = (uint16_t)D_us * 1000;
		
		isDelayInit =  1;
	}
}

/* 创建us级延时器*/
void Delay_Us(unsigned short usUnits)
{
	uint32_t temp;
	SysTick->CTRL = 0x00;			//关闭SysTick定时器
	SysTick->LOAD = usUnits * D_us; 		//延时重装载值	  		 
	SysTick->VAL  = 0x00;        	//清空计数器
	SysTick->CTRL |= 0x01 ;			//启动SysTick定时器  
	do
	{
		temp = SysTick->CTRL;
	}while( (temp & 0x01) && !(temp & (1 << 16) ) );	  	//等待延时结束  
	SysTick->CTRL = 0x00;						//关闭SysTick定时器
	SysTick->VAL  = 0X00;      					//清空计数器
}

/* 创建ms级延时器*/
void Delay_Ms(unsigned short msUnits)
{
	uint32_t temp;
	SysTick->CTRL = 0x00;			//关闭SysTick定时器
	SysTick->LOAD = msUnits * D_ms; 		//延时重装载值	  		 
	SysTick->VAL  = 0x00;        	//清空计数器
	SysTick->CTRL |= 0x01 ;			//启动SysTick定时器 
	
	do
	{
		temp = SysTick->CTRL;
	}while( (temp & 0x01) && !(temp & (1 << 16) ) );	  	//等待延时结束  
	
	SysTick->CTRL = 0x00;						//关闭SysTick定时器
	SysTick->VAL  = 0X00;      					//清空计数器	
}
