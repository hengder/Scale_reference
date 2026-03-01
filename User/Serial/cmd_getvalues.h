#ifndef   _CMD_GETVALUES_H
#define   _CMD_GETVALUES_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include <stdint.h>
#include "ascii_pro.h"

void Cmd_GetValues_Init(void);

/*
 * set transmit type
 */
uint8_t Cmd_GT(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GT_Restore(void);

uint8_t Cmd_Get_GT(void);

/* 
 * set transmit content
 */
uint8_t Cmd_GC(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GC_Restore(void);

uint8_t Cmd_Get_GC(void);

/*
 * set transmit drive type
 */
uint8_t Cmd_GD(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GD_Restore(void);

uint8_t Cmd_Get_GD(void);

/*
 * set transmit freq
 */
uint8_t Cmd_GF(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GF_Restore(void);

uint8_t Cmd_Get_GF(void);

/*
 * set transmit data var
 */
uint8_t Cmd_GV(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GV_Restore(void);

int Cmd_Get_GV(void);

/*
 * get measure value
 */
uint8_t Cmd_GM(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GM_Restore(void);

/*
 * get measure value
 */
uint8_t Cmd_GS(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GS_Restore(void);

/*
 * get electric voltage
 */
uint8_t Cmd_GE(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GE_Restore(void);

/*
 * get sensitivity
 */
uint8_t Cmd_GN(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GN_Restore(void);

/*
 * zero
 */
uint8_t Cmd_GZ(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_GZ_Restore(void);

long Cmd_Get_GZ(void);

uint8_t TimeDataSendHandle(uint32_t interval);

// uint8_t Cmd_Time_Data_Send(void);

#ifdef __cplusplus
}
#endif

#endif
