#ifndef   _TIM10_H
#define   _TIM10_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stdint.h"
// https://blog.csdn.net/MQ0522/article/details/113885320
void Tim10_Init(uint16_t tcon, uint16_t psc);
	 
void Tim10_Enable(void);

void Tim10_Disable(void);	 
	 
void Tim10_Reset(void);
	 
#ifdef __cplusplus
}
#endif

#endif
