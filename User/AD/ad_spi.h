#ifndef __AD_SPI_H__
#define __AD_SPI_H__

#include "stm32f10x.h"

#define  SPI_AD_CS_LOW()         GPIO_ResetBits( GPIOA, GPIO_Pin_4 )
#define  SPI_AD_CS_HIGH()        GPIO_SetBits( GPIOA, GPIO_Pin_4 )

void AD_SPI_Init(void);

unsigned char AD_SPI_SendByte(unsigned char data);

/***************************************************************************//**
 * @brief Reads data from SPI.
 *
 * @param slaveDeviceId - The ID of the selected slave device.
 * @param data - Data represents the write buffer as an input parameter and the
 *               read buffer as an output parameter.
 * @param bytesNumber - Number of bytes to read.
 *
 * @return Number of read bytes.
*******************************************************************************/
unsigned char AD_SPI_Write(unsigned char slaveDeviceId,
                unsigned char* data,
                unsigned char bytesNumber);

/***************************************************************************//**
 * @brief Writes data to SPI.
 *
 * @param slaveDeviceId - The ID of the selected slave device.
 * @param data - Data represents the write buffer.
 * @param bytesNumber - Number of bytes to write.
 *
 * @return Number of written bytes.
*******************************************************************************/
unsigned char AD_SPI_Read(unsigned char slaveDeviceId,
                       unsigned char* data,
                       unsigned char bytesNumber);

#endif /* __AD_SPI_H__ */
