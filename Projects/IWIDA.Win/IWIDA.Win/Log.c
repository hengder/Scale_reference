#include "log_usart.h"
#include "stdio.h"

static const char* level_output_info[] = {
		[LOG_LVL_ASSERT] = "A/",
		[LOG_LVL_ERROR] = "E/",
		[LOG_LVL_WARN] = "W/",
		[LOG_LVL_INFO] = "I/",
		[LOG_LVL_DEBUG] = "D/",
		[LOG_LVL_VERBOSE] = "V/",
};

void Log_Usart_Init(uint32_t bound)
{

}

void Log_Str(uint8_t level, const char* message)
{
	if (LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
	{
		printf("%s%s\r\n", level_output_info[level], message);
	}
}

void Log_Hex(uint8_t level, const char* message, uint32_t data)
{
	if (LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
	{
		printf("%s%s/%x\r\n", level_output_info[level], message, data);
	}
}

void Log_Ul(uint8_t level, const char* message, unsigned long data)
{
	if (LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
	{
		printf("%s%s/%ld\r\n", level_output_info[level], message, data);
	}
}

void Log_Float(uint8_t level, const char* message, float data)
{
	if (LOG_OUTPUT_ENABLE && (level <= LOG_OUTPUT_LVL))
	{
		printf("%s%s/%f\r\n", level_output_info[level], message, data);
	}
}