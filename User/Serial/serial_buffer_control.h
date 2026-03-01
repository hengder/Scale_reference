#ifndef   _SERIAL_BUFFER_CONTROL_H
#define   _SERIAL_BUFFER_CONTROL_H

#ifdef __cplusplus
 extern "C" {
#endif 

#include "stdint.h"

uint8_t Serial_Buff_Init(void);
void Serial_Buff_Flush(void);
uint8_t Serial_Buff_Avaiable(void);
uint8_t Serial_Read(void);
void Serial_Write(uint8_t data);

void Serial_Interval_Inc(void);

#ifdef __cplusplus
}
#endif

#endif
