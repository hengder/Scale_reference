#ifndef   _CMD_BASE_H
#define   _CMD_BASE_H

#ifdef __cplusplus
 extern "C" {
#endif

#include <stdint.h>
#include "ascii_pro.h"

uint8_t Cmd_Single_Parm(Cmd_Contentdpe_t cmdContent, const char* envName, char minValue, char maxValue);
uint8_t Cmd_Single_Parm_Set(Cmd_Contentdpe_t cmdContent, const char* envName, char minValue, char maxValue, char* setValue);

uint8_t Cmd_Single_Parm_Int(Cmd_Contentdpe_t cmdContent, const char* envName, int minValue, int maxValue);
uint8_t Cmd_Single_Parm_Int_Set(Cmd_Contentdpe_t cmdContent, const char* envName, int minValue, int maxValue, int* setValue);

#ifdef __cplusplus
}
#endif

#endif
