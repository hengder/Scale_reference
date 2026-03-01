#ifndef _X_QUEUE_H
#define _X_QUEUE_H

#ifdef __cplusplus
extern "C" {
#endif 

#include <stdint.h>

void Queue_Init(void);

int8_t Queue_IsFull(void);

int8_t Queue_IsEmpty(void);

uint8_t Queue_Size(void);

void Queue_Push(int32_t value);

int32_t Queue_Pop(void);

void Queue_Clear(void);

#ifdef __cplusplus
}
#endif

#endif 
