#ifndef   _DELAY_H
#define   _DELAY_H

#include "stdint.h"

/* 初始化延时 */
void Delay_Init(void);

/* 创建us级延时器*/
void Delay_Us(unsigned short usUnits);

/* 创建ms级延时器*/
void Delay_Ms(unsigned short usUnits);


#endif

