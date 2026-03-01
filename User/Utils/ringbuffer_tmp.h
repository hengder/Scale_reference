// http://blog.pkh.me/p/20-templating-in-c.html

#include <stdint.h>

#if defined(TEMPLATE_U8)
#define RENAME(N)   N ## _u8
#define TYPE        uint8_t
#elif defined(TEMPLATE_U32)
#define RENAME(N)   N ## _u32
#define TYPE    uint32_t
#endif

typedef struct {
	TYPE* pBuff;
	TYPE* pEnd;  // pBuff + legnth
	TYPE* wp;    // Write Point
	TYPE* rp;    // Read Point
	uint16_t length;
	uint8_t  flagOverflow; // set when buffer overflowed
} RENAME(RingBuffer);


void RENAME(Rb_Init)(RENAME(RingBuffer)* pRingBuff, TYPE* buff, uint16_t length);
void RENAME(Rb_Clear)(RENAME(RingBuffer)* pRingBuff);
void RENAME(Rb_Push)(RENAME(RingBuffer)* pRingBuff, TYPE value);
TYPE RENAME(Rb_Pop)(RENAME(RingBuffer)* pRingBuff);
uint16_t RENAME(Rb_GetCount)(const RENAME(RingBuffer)* pRingBuff);
int8_t RENAME(Rb_IsEmpty)(const RENAME(RingBuffer)* pRingBuff);
int8_t RENAME(Rb_IsFull)(const RENAME(RingBuffer)* pRingBuff);
void RENAME(Rb_Pushes)(RENAME(RingBuffer)* pRingBuff, TYPE* value, uint8_t count);

#undef RENAME
#undef TYPE
