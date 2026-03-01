#ifndef __RINGBUFFER_H
#define __RINGBUFFER_H

#ifdef __cplusplus
 extern "C" {
#endif 

#include "stdint.h"

typedef struct {
	uint8_t* pBuff;
	uint8_t* pEnd;  // pBuff + legnth
	uint8_t* wp;    // Write Point
	uint8_t* rp;    // Read Point
	uint16_t length;
	uint8_t  flagOverflow; // set when buffer overflowed
} RingBuffer_u8;


void Rb_Init_u8(RingBuffer_u8* pRingBuff, uint8_t* buff, uint16_t length);
void Rb_Clear_u8(RingBuffer_u8* pRingBuff);
void Rb_Push_u8(RingBuffer_u8* pRingBuff, uint8_t value);
uint8_t Rb_Pop_u8(RingBuffer_u8* pRingBuff);
uint16_t Rb_GetCount_u8(const RingBuffer_u8* pRingBuff);
int8_t Rb_IsEmpty_u8(const RingBuffer_u8* pRingBuff);
int8_t Rb_IsFull_u8(const RingBuffer_u8* pRingBuff);
void Rb_Pushes_u8(RingBuffer_u8* pRingBuff, uint8_t* value, uint8_t count);

//#define TEMPLATE_U8
//#include "ringbuffer_tmp.h"
//#undef TEMPLATE_U8

//#define TEMPLATE_U32
//#include "ringbuffer_tmp.h"
//#undef TEMPLATE_U32

#ifdef __cplusplus
}
#endif

#endif 
