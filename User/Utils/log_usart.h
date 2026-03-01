#ifndef   _LOG_USART_H
#define   _LOG_USART_H
#include "stdint.h"

#define LOG_LVL_ASSERT                      0
#define LOG_LVL_ERROR                       1
#define LOG_LVL_WARN                        2
#define LOG_LVL_INFO                        3
#define LOG_LVL_DEBUG                       4
#define LOG_LVL_VERBOSE                     5

#define LOG_OUTPUT_ENABLE                   0

#define LOG_OUTPUT_LVL                          LOG_LVL_VERBOSE

void Log_Usart_Init(void);

void Log_Str(uint8_t level, const char* message);

void Log_Hex(uint8_t level, const char* message, uint32_t data);

void Log_Ul(uint8_t level, const char* message, unsigned long data);

void Log_Float(uint8_t level, const char* message, float data);

#endif

