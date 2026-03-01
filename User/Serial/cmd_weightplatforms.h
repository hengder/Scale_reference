#ifndef   _CMD_WEIGHTPLATFORMS_H
#define   _CMD_WEIGHTPLATFORMS_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include <stdint.h>
#include "ascii_pro.h"

void Cmd_Weight_Platforms_Init(void);

uint8_t Cmd_PG(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_PG_Restore(void);

uint8_t Cmd_PN(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_PN_Restore(void);

uint8_t Cmd_PT(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_PT_Restore(void);

long Cmd_Get_PT(void);

#ifdef __cplusplus
}
#endif

#endif
