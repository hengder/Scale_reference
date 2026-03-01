#ifndef   _CMD_MEASURES_H
#define   _CMD_MEASURES_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include <stdint.h>
#include "ascii_pro.h"

uint8_t Cmd_MA(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_MA_Restore(void);

/*
 * 产品的通信地址
 */
uint8_t Cmd_Get_MA(void);

uint8_t Cmd_MB(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_MB_Restore(void);

/*
 * 产品的通信波特率
 */
uint8_t Cmd_Get_MB(void);

uint8_t Cmd_MF(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_MF_Restore(void);

/*
 * 产品的通信数据帧格式
 */
uint8_t Cmd_Get_MF(void);
	 
uint8_t Cmd_MP(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_MP_Restore(void);

/*
 * 产品的协议类型
 */
uint8_t Cmd_Get_MP(void);

#ifdef __cplusplus
}
#endif

#endif
