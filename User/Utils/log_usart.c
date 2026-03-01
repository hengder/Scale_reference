#include "log_usart.h"
#include "stm32f10x.h"
#include "stdio.h"
#include "serial.h"

static const char *level_output_info[] = {
		[LOG_LVL_ASSERT]  = "A/",
		[LOG_LVL_ERROR]   = "E/",
		[LOG_LVL_WARN]    = "W/",
		[LOG_LVL_INFO]    = "I/",
		[LOG_LVL_DEBUG]   = "D/",
		[LOG_LVL_VERBOSE] = "V/",
};

// 开启USART1和USART2
void Log_Usart_Init(void)
{
//		GPIO_InitTypeDef GPIO_InitStruct;   //定义GPIO结构体变量
//		USART_InitTypeDef USART_InitStruct;   //定义串口结构体变量
//		
//		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_USART1,ENABLE);   //使能GPIOC的时钟
//		
//		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9;   //配置TX引脚
//		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;   //配置PA9为复用推挽输出
//		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;   //配置PA9速率
//		GPIO_Init(GPIOA,&GPIO_InitStruct);   //GPIO初始化函数
//		
//		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_10;   //配置RX引脚
//		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN_FLOATING;   //配置PA10为浮空输入
//		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;   //配置PA10速率
//		GPIO_Init(GPIOA,&GPIO_InitStruct);   //GPIO初始化函数
//		
//		
//		USART_InitStruct.USART_Mode=USART_Mode_Tx|USART_Mode_Rx;   //发送接收模式
//		USART_InitStruct.USART_Parity=USART_Parity_No;   //无奇偶校验
//		USART_InitStruct.USART_BaudRate=bound;   //波特率
//		USART_InitStruct.USART_StopBits=USART_StopBits_1;   //停止位1位
//		USART_InitStruct.USART_WordLength=USART_WordLength_8b;   //字长8位
//		USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;   //无硬件数据流控制
//		USART_Init(USART1,&USART_InitStruct);   //串口初始化函数
//		
//		USART_Cmd(USART1,ENABLE);   //使能USART1
//			
//			
//			
//		RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);   //使能时钟
//		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);   //使能GPIO的时钟
//			
//		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_2;   //配置TX引脚
//		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;   //配置PA2为复用推挽输出
//		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;   //配置PA2速率
//		GPIO_Init(GPIOA,&GPIO_InitStruct);   //GPIO初始化函数
//		
//		GPIO_InitStruct.GPIO_Pin=GPIO_Pin_3;   //配置RX引脚
//		GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IN_FLOATING;   //配置PA3为浮空输入
//		GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;   //配置PA3速率
//		GPIO_Init(GPIOA,&GPIO_InitStruct);   //GPIO初始化函数
//		
//		
//		USART_InitStruct.USART_Mode=USART_Mode_Tx|USART_Mode_Rx;   //发送接收模式
//		USART_InitStruct.USART_Parity=USART_Parity_No;   //无奇偶校验
//		USART_InitStruct.USART_BaudRate=bound;   //波特率
//		USART_InitStruct.USART_StopBits=USART_StopBits_1;   //停止位1位
//		USART_InitStruct.USART_WordLength=USART_WordLength_8b;   //字长8位
//		USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;   //无硬件数据流控制
//		USART_Init(USART2,&USART_InitStruct);   //串口初始化函数
//		
//		USART_Cmd(USART2,ENABLE);   //使能USART2
    
}


int fputc(int ch, FILE *f)   //printf重定向函数
{
	  if(Serial_IsInit() == 1)
		{
			USART_SendData(USART1,(uint8_t)ch);   //发送一字节数据
			while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);   //等待发送完成
		}
    
//    USART_SendData(USART2,(uint8_t)ch);   //发送一字节数据
//    while(USART_GetFlagStatus(USART2,USART_FLAG_TXE) == RESET);   //等待发送完成
		return ch;
}

// d: 按十进制整型数据的实际长度输出 
// ld: 长整型数据 
// md: m 为指定的输出字段的宽度。如果数据的位数小于 m，则左端补以空格，若大于 m，则按实际位数输出
// c: 输出一个字符
// f: 输出实数
// mf: 输出实数时小数点后保留m位
// o:八进制输出
// s: 输出字符串
void Log_Str(uint8_t level, const char* message)
{
		if(LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
		{
			printf("%s%s\r\n", level_output_info[level], message);
		}	
}

void Log_Hex(uint8_t level, const char* message, uint32_t data)
{
		if(LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
		{
			printf("%s%s/%x\r\n", level_output_info[level], message, data);
		}
}

void Log_Ul(uint8_t level, const char* message, unsigned long data)
{
	  if(LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
		{
			printf("%s%s/%ld\r\n", level_output_info[level], message, data);
		}
}

void Log_Float(uint8_t level, const char* message, float data)
{
	  if(LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
		{
			printf("%s%s/%f\r\n", level_output_info[level], message, data);
		}
}
