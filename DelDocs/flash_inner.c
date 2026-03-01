#include "flash_inner.h"
#include "stm32f10x.h"

#if defined (STM32F10X_HD) || defined (STM32F10X_HD_VL) || defined (STM32F10X_CL) || defined (STM32F10X_XL)
  #define FLASH_PAGE_SIZE    ((uint16_t)0x800)
#else
  #define FLASH_PAGE_SIZE    ((uint16_t)0x400)
#endif

#define BANK1_WRITE_START_ADDR  ((uint32_t)0x08008000) // 写入启始地址
#define BANK1_WRITE_END_ADDR    ((uint32_t)0x0800C000) // 写入结束地址
#ifdef STM32F10X_XL
 #define BANK2_WRITE_START_ADDR   ((uint32_t)0x08088000)
 #define BANK2_WRITE_END_ADDR     ((uint32_t)0x0808C000)
#endif /* STM32F10X_XL */

uint32_t NbrOfPage = 0x00;
uint32_t EraseCounter = 0x00, Address = 0x00;
volatile FLASH_Status FLASHStatus = FLASH_COMPLETE;

uint16_t Flash_ReadHalfWord(uint32_t address)
{
	  return *(__IO uint16_t*)address; 
}
	 
void Flash_ReadDatas(uint32_t startAddress, uint16_t *data, uint16_t count)
{
	  uint16_t index;
    for(index = 0; index < count; index++)
    {
				data[index] = Flash_ReadHalfWord(startAddress + index * 2);
    }
}

void Flash_WriteDatas(uint32_t startAddress, uint16_t *data, uint16_t count)
{
	  uint32_t endAddress = startAddress + count * 2;
	  uint16_t index = 0;
		if((startAddress < BANK1_WRITE_START_ADDR) ||(endAddress >= BANK1_WRITE_END_ADDR))
		{
				return;//非法地址
		}
		FLASH_UnlockBank1();         //解锁写保护

		// NbrOfPage = (BANK1_WRITE_END_ADDR - BANK1_WRITE_START_ADDR) / FLASH_PAGE_SIZE; // 计算要擦除的页
		NbrOfPage = (endAddress - BANK1_WRITE_START_ADDR) / FLASH_PAGE_SIZE; // 计算要擦除的页
		
		FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR);	
		
		/* Erase the FLASH pages */
		for(EraseCounter = 0; (EraseCounter < NbrOfPage) && (FLASHStatus == FLASH_COMPLETE); EraseCounter++)
		{
				FLASHStatus = FLASH_ErasePage(BANK1_WRITE_START_ADDR + (FLASH_PAGE_SIZE * EraseCounter));
		}

//		while((Address < BANK1_WRITE_END_ADDR) && (FLASHStatus == FLASH_COMPLETE))
//		{
//			FLASHStatus = FLASH_ProgramWord(Address, Data);
//			Address = Address + 4;
//		}
	
		for(index = 0; index < count; index++)
		{
			  // 半个字的写入数据
				FLASH_ProgramHalfWord(startAddress + index * 2, data[index]);
		}

		FLASH_LockBank1();//上锁写保护
}
