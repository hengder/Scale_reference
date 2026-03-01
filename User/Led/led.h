#ifndef   _LED_H
#define   _LED_H

#include "stdint.h"

void LED_Init(void);
void LED_On(void);
void LED_Off(void);

uint8_t LED_Status(void);

#endif

