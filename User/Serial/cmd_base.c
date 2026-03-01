/****************************************************
 * author: xue
 * version: v1.0.1
 * modify:
 *     1. send cmd add Lock handler
 * refrence:
 *     1. 
 ***************************************************/
#include "cmd_base.h"
#include "util.h"
#include "serial.h"
#include "pro_env.h"
#include <stdlib.h>
//#include "log_usart.h"
#include <string.h>
#include "cmd_systems.h"

char strSingle[4] = {0};
char strInt[12] = {0};

uint8_t Cmd_Single_Parm(Cmd_Contentdpe_t cmdContent, const char* envName, char minValue, char maxValue)
{
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(pe_get_char(envName), strSingle, 10);
		cmdContent.param[0] = strSingle;
		//cmdContent.param[0] = strSingle;
		//cmdContent.param[0] = "1";
		cmdContent.paramCount = 1;
//		Log_Str(LOG_LVL_DEBUG, strSingle);
		Serial_Send_Cmd(cmdContent);
	}
	else if (cmdContent.paramCount == 1)
	{
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		tv = atoi(cmdContent.param[0]);
		if (tv >= minValue && tv <= maxValue)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (tv != (uint8_t)pe_get_char(envName))
			{
				pe_set_char(envName, (char)tv);
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			Serial_Send_OkCmd(cmdContent);			
		}
		else
		{
			Serial_Send_ParaErrorCmd(cmdContent);
			return 0;
		}
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_Single_Parm_Set(Cmd_Contentdpe_t cmdContent, const char* envName, char minValue, char maxValue, char* setValue)
{
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(pe_get_char(envName), strSingle, 10);
		cmdContent.param[0] = strSingle;
		//cmdContent.param[0] = strSingle;
		//cmdContent.param[0] = "1";
		cmdContent.paramCount = 1;
//		Log_Str(LOG_LVL_DEBUG, strSingle);
		Serial_Send_Cmd(cmdContent);
	}
	else if (cmdContent.paramCount == 1)
	{
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		tv = atoi(cmdContent.param[0]);
		if (tv >= minValue && tv <= maxValue)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (tv != (uint8_t)pe_get_char(envName))
			{
				pe_set_char(envName, (char)tv);
				*setValue = (char)tv;
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			Serial_Send_OkCmd(cmdContent);			
		}
		else
		{
			Serial_Send_ParaErrorCmd(cmdContent);
			return 0;
		}
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_Single_Parm_Int(Cmd_Contentdpe_t cmdContent, const char* envName, int minValue, int maxValue)
{
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(pe_get_int(envName), strInt, 10);
		cmdContent.param[0] = strInt;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else if (cmdContent.paramCount == 1)
	{
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		tv = atoi(cmdContent.param[0]);
		if (tv >= minValue && tv <= maxValue)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (tv != pe_get_int(envName))
			{
				pe_set_int(envName, tv);
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			Serial_Send_OkCmd(cmdContent);
		}
		else
		{
			Serial_Send_ParaErrorCmd(cmdContent);
			return 0;
		}
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_Single_Parm_Int_Set(Cmd_Contentdpe_t cmdContent, const char* envName, int minValue, int maxValue, int* setValue)
{
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(pe_get_int(envName), strInt, 10);
		cmdContent.param[0] = strInt;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else if (cmdContent.paramCount == 1)
	{
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		tv = atoi(cmdContent.param[0]);
		if (tv >= minValue && tv <= maxValue)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (tv != pe_get_int(envName))
			{
				pe_set_int(envName, tv);
				*setValue = tv;
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			Serial_Send_OkCmd(cmdContent);
		}
		else
		{
			Serial_Send_ParaErrorCmd(cmdContent);
			return 0;
		}
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}
