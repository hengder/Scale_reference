#ifndef   _CMD_FILTERS_H
#define   _CMD_FILTERS_H

#ifdef __cplusplus
 extern "C" {
#endif 

#include <stdint.h>
#include "ascii_pro.h"

uint8_t Cmd_Filters_Init(void);

/*set fliter count*/
uint8_t Cmd_FC(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_FC_Restore(void);

int Cmd_Get_FC(void);

#ifdef __cplusplus
}
#endif

#endif
