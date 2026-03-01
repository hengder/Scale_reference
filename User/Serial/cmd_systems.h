#ifndef   _CMD_SYSTEMS_H
#define   _CMD_SYSTEMS_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include "stdint.h"
#include "ascii_pro.h"


uint8_t Cmd_SV(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_SV_Restore(void);

const char* Cmd_Get_SV(void);

uint8_t Cmd_SI(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_SI_Restore(void);

const char* Cmd_Get_SI(void);

uint8_t Cmd_SC(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_SC_Restore(void);

uint32_t Cmd_Get_SC(void);

uint8_t Cmd_SR(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_SR_Restore(void);

uint8_t Cmd_SL(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_SL_Restore(void);

uint8_t Cmd_Get_SL(void);

uint8_t Cmd_SE(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_SE_Restore(void);

#ifdef __cplusplus
}
#endif

#endif
