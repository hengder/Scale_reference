#ifndef   _TIM_H
#define   _TIM_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "stdint.h"
// https://blog.csdn.net/MQ0522/article/details/113885320
void Tim_Init(uint16_t tcon, uint16_t psc);
	 
void Tim_Enable(void);

void Tim_Disable(void);	 
	 
void Tim_Reset(void);
	 
#ifdef __cplusplus
}
#endif

#endif
