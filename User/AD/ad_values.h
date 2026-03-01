#ifndef __AD_VALUES_H
#define __AD_VALUES_H

#ifdef __cplusplus
 extern "C" {
#endif 

#include <stdint.h>

uint8_t Ad_Values_Init(void);

void Ad_Add_Temperature(uint8_t ad, uint32_t temp);

void Ad_Add_Value(uint8_t ad, uint8_t channel, uint32_t value);

uint32_t Ad_Get_Temperature(uint8_t ad);

uint32_t Ad_Get_Value(uint8_t ad, uint8_t channel);

#ifdef __cplusplus
}
#endif

#endif 
