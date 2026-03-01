#ifndef   _CMD_ADS_H
#define   _CMD_ADS_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include <stdint.h>
#include "ascii_pro.h"

/*
 * set gain
 */
uint8_t Cmd_Get_AG(void);

uint8_t Cmd_AG(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_AG_Restore(void);

/*
 * set polarity
 */
uint8_t Cmd_Get_AP(void);

uint8_t Cmd_AP(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_AP_Restore(void);

/*
 * set convertion
 */
int Cmd_Get_AC(void);

uint8_t Cmd_AC(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_AC_Restore(void);

/*
 * set jili
 */
uint8_t Cmd_Get_AT(void);

uint8_t Cmd_AT(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_AT_Restore(void);

/*
 * set filter
 */
uint8_t Cmd_Get_AF(void);

uint8_t Cmd_AF(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_AF_Restore(void);

/*
 * get temp
 */
uint8_t Cmd_AE(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_AE_Restore(void);

#ifdef __cplusplus
}
#endif

#endif
