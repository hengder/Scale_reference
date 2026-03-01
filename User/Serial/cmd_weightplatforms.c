/****************************************************
 * author: xue
 * version: v1.0.2
 * modify:
 *     1. add handler
 *     2. add imple
 * refrence:
 *     1. 
 ***************************************************/
#include "cmd_weightplatforms.h"
#include "pro_env.h"
#include "cmd_base.h"
#include "handler_values.h"
#include "cmd_calibrations.h"
#include "ad_values.h"
#include "AD7195.h"
#include "cmd_getvalues.h"
#include <math.h>
#include <stdio.h>
#include "cmd_base.h"
#include "serial.h"

static int PT_DEFAULT = 0;

#define VAR_PT "xp_pt"

char pStrVal[10] = {0};

static int extPt;

void Cmd_Weight_Platforms_Init(void)
{
	extPt = pe_get_int(VAR_PT);
}

uint8_t Cmd_PG(Cmd_Contentdpe_t cmdContent)
{
	double value = 0.0;
	double adValue = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 20.0 - Cmd_Get_GZ() / 20.0;
	uint8_t posValue = Cmd_Get_CP();
	if (cmdContent.paramCount == 0)
	{
		switch(Cmd_Get_CT())
		{
			case 1:
				value = Handler_NLine(Cmd_Get_CN_MV(), Cmd_Get_CN_ME(), Cmd_Get_CU(), 
					adValue);
				break;
			default:
				value = Handler_ZeroFull(Cmd_Get_CZ(), 0,
					Cmd_Get_CF_MV(), Cmd_Get_CF_ME(), adValue);
				break;
		}
		// value = ((long)(value + 0.5)) / pow(10, posValue);
		value /= pow(10, posValue);
		sprintf(pStrVal, "%.*f", posValue, value);
		cmdContent.param[0] = pStrVal;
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

uint8_t Cmd_PG_Restore(void)
{
	return 1;
}

uint8_t Cmd_PN(Cmd_Contentdpe_t cmdContent)
{
	double value = 0.0;
	double adValue = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 20.0 - Cmd_Get_GZ() / 20.0;
	uint8_t posValue = Cmd_Get_CP();
	if (cmdContent.paramCount == 0)
	{
		switch(Cmd_Get_CT())
		{
			case 1:
				value = Handler_NLine(Cmd_Get_CN_MV(), Cmd_Get_CN_ME(), Cmd_Get_CU(), 
					adValue);
				break;
			default:
				value = Handler_ZeroFull(Cmd_Get_CZ(), 0,
					Cmd_Get_CF_MV(), Cmd_Get_CF_ME(), adValue);
				break;
		}
		// value = ((long)(value + 0.5)) / pow(10, posValue);
		value -= extPt;
		value /= pow(10, posValue);
		sprintf(pStrVal, "%.*f", posValue, value);
		cmdContent.param[0] = pStrVal;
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

uint8_t Cmd_PN_Restore(void)
{
	return 1;
}

uint8_t Cmd_PT(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Int_Set(cmdContent, VAR_PT, 0, 999999, &extPt);
}

uint8_t Cmd_PT_Restore(void)
{
	pe_set_int(VAR_PT, PT_DEFAULT);
	return 1;
}

long Cmd_Get_PT(void)
{
	return extPt;
}
