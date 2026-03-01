/****************************************************
 * author: xue
 * version: v1.0.3
 * modify:
 *     1. add se cmd
 *     2. update sl cmd set error
 *     3. cmd_sr add Lock handler
 * refrence:
 *     1. 
 ***************************************************/
#include "cmd_systems.h"
#include "ascii_pro.h"
#include "serial.h"
#include "pro_env.h"
#include "util.h"
#include <string.h>
#include <stdlib.h>
#include "log_usart.h"

#define SV_DEFAULT "1.0.0";
#define SI_DEFAULT "IDI-DA"
#define SL_DEFAULT 0
#define SL_LOCK_STR "IWIUL"
#define SE_DEFAULT "000000000"
#define SE_SET_STR "XSC"

#define VAR_SL "xp_sl"
#define VAR_SE "xp_se"

char strSys[4] = {0};
char strSe[10] = {0};

uint8_t Cmd_SV(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{
		cmdContent.param[0] = SV_DEFAULT;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_SV_Restore(void)
{
	return 1;
}

const char* Cmd_Get_SV(void)
{
	return SV_DEFAULT;
}

uint8_t Cmd_SI(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{
		cmdContent.param[0] = SI_DEFAULT;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_SI_Restore(void)
{
	return 1;
}

const char* Cmd_Get_SI(void)
{
	return SI_DEFAULT;
}

uint8_t Cmd_SC(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{
		// pe_get_char_array("boot_times", cmdContent.param[0]);
		cmdContent.param[0] = ef_get_env("boot_times");
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_SC_Restore(void)
{
	return 1;
}

uint32_t Cmd_Get_SC(void)
{
	return atol(ef_get_env("boot_times"));
}

uint8_t Cmd_SR(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{
		if(Cmd_Get_SL() == 1)
		{
			return Serial_Send_LockCmd(cmdContent);
		}
		if (Ascii_Restore_Cmd())
		{
			Serial_Send_OkCmd(cmdContent);
		}
		else
		{
			Serial_Send_UnknowErrorCmd(cmdContent);
		}
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_SR_Restore(void)
{
	return 1;
}

uint8_t Cmd_SL(Cmd_Contentdpe_t cmdContent)
{
//	char tsl;
	if (cmdContent.paramCount == 0)
	{
			x_itoa(pe_get_char(VAR_SL), strSys, 10);
		  cmdContent.param[0] = strSys;
			cmdContent.paramCount = 1;
			Serial_Send_Cmd(cmdContent);
	}
	else if(cmdContent.paramCount == 1)
	{
		Str2Upper(cmdContent.param[0]);
		
		if (strcmp(cmdContent.param[0], SL_LOCK_STR) == 0)
		{
//				tsl = pe_get_char(VAR_SL);
//			  if(tsl == 1)
//				{
//					pe_set_char(VAR_SL, 0);
//				}
			pe_set_char(VAR_SL, 0);
			Serial_Send_OkCmd(cmdContent);
		}
		else
	  {
//				tsl = pe_get_char(VAR_SL);
//			  if(tsl == 0)
//				{
//					pe_set_char(VAR_SL, 1);
//				}
			pe_set_char(VAR_SL, 1);
			Serial_Send_OkCmd(cmdContent);
		}
	}
	else {
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_SL_Restore(void)
{
	pe_set_char(VAR_SL, SL_DEFAULT);
	return 1;
}

uint8_t Cmd_Get_SL(void)
{
	return pe_get_char(VAR_SL);
}

uint8_t Cmd_SE(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{
		strcpy(strSe, ef_get_env(VAR_SE));
		cmdContent.param[0] = strSe;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else if(cmdContent.paramCount == 2)
	{
		Str2Upper(cmdContent.param[0]);
//		Log_Str(LOG_LVL_DEBUG, cmdContent.param[0]);
//		Log_Str(LOG_LVL_DEBUG, SE_SET_STR);
//		Log_Hex(LOG_LVL_DEBUG, "bj", strcmp(cmdContent.param[0], SE_SET_STR));
		if(strcmp(cmdContent.param[0], SE_SET_STR) == 0)
		{
//			Log_Str(LOG_LVL_DEBUG, cmdContent.param[1]);
//			Log_Hex(LOG_LVL_DEBUG, "bj2", strlen(cmdContent.param[1]));
//			Log_Hex(LOG_LVL_DEBUG, "bj2", IsAllChar(strSe, '0'));
			if(strlen(cmdContent.param[1]) == 9 && (IsAllChar(cmdContent.param[1], '0') != 1))
			{
				ef_set_env(VAR_SE, cmdContent.param[1]);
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
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_SE_Restore(void)
{
//	strcpy(strSe, ef_get_env(VAR_SE));
//	if((strlen(strSe) == 9) && (IsAllChar(strSe, '0') != 1))
//	{
//		ef_set_env(VAR_SE, strSe);
//	}
//	else
//	{
//		ef_set_env(VAR_SE, SE_DEFAULT);
//	}	
	return 1;
}
