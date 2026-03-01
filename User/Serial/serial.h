#ifndef   _SERIAL_USART_H
#define   _SERIAL_USART_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include "stdint.h"
#include "ascii_pro.h"

// 串口通信
//https://www.cnblogs.com/ChurF-Lin/p/10809000.html HAL
//https://blog.csdn.net/qq_35281599/article/details/80299770?utm_medium=distribute.pc_relevant.none-task-blog-2%7Edefault%7EBlogCommendFromMachineLearnPai2%7Edefault-1.control&depth_1-utm_source=distribute.pc_relevant.none-task-blog-2%7Edefault%7EBlogCommendFromMachineLearnPai2%7Edefault-1.control
// HAL库介绍-USART
//https://blog.csdn.net/LSX312441548/article/details/105100849/?utm_medium=distribute.pc_relevant.none-task-blog-baidujs_title-0&spm=1001.2101.3001.4242

void Serial_USART_Init(void);

void Serial_Send_Data(uint8_t *data, uint8_t length);

void Serial_Send_String(char* str);

void Serial_Send_Char(char str);

void Serial_Send_Cmd(Cmd_Contentdpe_t msg);

void Serial_Send_OkCmd(Cmd_Contentdpe_t msg);

uint8_t Serial_Send_LockCmd(Cmd_Contentdpe_t msg);

void Serial_Send_ParaErrorCmd(Cmd_Contentdpe_t msg);

void Serial_Send_UnknowErrorCmd(Cmd_Contentdpe_t msg);

uint8_t Uart_Send_Data(void* buffer, uint8_t size);

uint8_t Serial_IsInit(void);

void Usart_ReceiveData(uint16_t length);

uint16_t Get_Receive_Buffer_Size(void);

#ifdef __cplusplus
}
#endif

#endif
