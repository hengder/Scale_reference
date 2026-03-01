#ifndef   _FLASH_INNER_H
#define   _FLASH_INNER_H

#ifdef __cplusplus
 extern "C" {
#endif
	
#include "stdint.h"

// https://www.cnblogs.com/pertor/p/9484663.html
	 
uint16_t Flash_ReadHalfWord(uint32_t address);
	 
void Flash_ReadDatas(uint32_t startAddress, uint16_t *data, uint16_t count);

void Flash_WriteDatas(uint32_t startAddress, uint16_t *data, uint16_t count);	 
	 
#ifdef __cplusplus
}
#endif

#endif
