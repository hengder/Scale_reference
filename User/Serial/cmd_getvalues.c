/****************************************************
 * author: xue
 * version: v1.0.3
 * modify:
 *     1. update send base of time
 *     2. update GV pos base on calibration
 *     3. update GZ function
 * refrence:
 *     1. 
 ***************************************************/
#include "cmd_getvalues.h"
#include "serial.h"
#include "log_usart.h"
#include "util.h"
#include <stdlib.h>
#include "pro_env.h"
#include "cmd_base.h"
#include "ad_values.h"
#include "AD7195.h"
#include <stdio.h>
#include "cmd_measures.h"
#include "handler_values.h"
#include "cmd_calibrations.h"
#include <math.h>

static uint8_t GT_DEFAULT = 0;
static uint8_t GC_DEFAULT = 0;
static uint8_t GD_DEFAULT = 0;
static uint8_t GF_DEFAULT = 3;
static int GV_DEFAULT = 1000;
static long GZ_DEFAULT = 0;

#define VAR_GT "xp_gt"
#define VAR_GC "xp_gc"
#define VAR_GD "xp_gd"
#define VAR_GF "xp_gf"
#define VAR_GV "xp_gv"
#define VAR_GZ "xp_gz"

char strVal[10] = {0};
char strAddr[5] = {0};
float fVal = 0.0;
//uint32_t clearVal = 0;

static char extGt;
static char extGc;
static char extGd;
static int extGv;
static char extGf;
static long extGz;

//static uint8_t timeSendFlag = 0;

Cmd_Contentdpe_t tmpContent;

void Cmd_GetValues_Init(void)
{
	extGt = pe_get_char(VAR_GT);
	extGc = pe_get_char(VAR_GC);
	extGd = pe_get_char(VAR_GD);
	extGf = pe_get_char(VAR_GF);
	extGv = pe_get_int(VAR_GV);
	extGz = pe_get_long(VAR_GZ);
}

/*
 * set transmit type
 */
uint8_t Cmd_GT(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Set(cmdContent, VAR_GT, 0, 1, &extGt);
}

uint8_t Cmd_GT_Restore(void)
{
	pe_set_char(VAR_GT, GT_DEFAULT);
//	extGt = GT_DEFAULT;
	return 1;
}

uint8_t Cmd_Get_GT(void)
{
	return extGt;
}

/* 
 * set transmit content
 */
uint8_t Cmd_GC(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Set(cmdContent, VAR_GC, 0, 3, &extGc);
}

uint8_t Cmd_GC_Restore(void)
{
	pe_set_char(VAR_GC, GC_DEFAULT);
//	extGc = GC_DEFAULT;
	return 1;
}

uint8_t Cmd_Get_GC(void)
{
	return extGc;
}

/*
 * set transmit drive type
 */
uint8_t Cmd_GD(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Set(cmdContent, VAR_GD, 0, 1, &extGd);
}

uint8_t Cmd_GD_Restore(void)
{
	pe_set_char(VAR_GD, GD_DEFAULT);
//extGd = GD_DEFAULT;
	return 1;
}

uint8_t Cmd_Get_GD(void)
{
	return extGd;
}

/*
 * set transmit freq
 */
uint8_t Cmd_GF(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Set(cmdContent, VAR_GF, 0, 7, &extGf);
}

uint8_t Cmd_GF_Restore(void)
{
	pe_set_char(VAR_GF, GF_DEFAULT);
//	extGf = GF_DEFAULT;
	return 1;
}

uint8_t Cmd_Get_GF(void)
{
	return extGf;
}

/*
 * set transmit data var
 */
uint8_t Cmd_GV(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Int_Set(cmdContent, VAR_GC, 0, 1000000, &extGv);
}

uint8_t Cmd_GV_Restore(void)
{
	pe_set_int(VAR_GV, GV_DEFAULT);
//	extGv = GV_DEFAULT;
	return 1;
}

int Cmd_Get_GV(void)
{
	return extGv;
}

/*
 * get measure value
 */
uint8_t Cmd_GM(Cmd_Contentdpe_t cmdContent)
{
	double value = 0.0;
	double adValue = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 20.0 - extGz / 20.0;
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
		sprintf(strVal, "%.*f", posValue, value);
		cmdContent.param[0] = strVal;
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

uint8_t Cmd_GM_Restore(void)
{
	return 1;
}

/*
 * get ad value
 */
uint8_t Cmd_GS(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{	
		//x_itoa(Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M), strVal, 10);
		sprintf(strVal, "%u", Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M));
		cmdContent.param[0] = strVal;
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

uint8_t Cmd_GS_Restore(void)
{
	return 1;
}

/*
 * get electric voltage
 */
uint8_t Cmd_GE(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{	
		fVal = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 400000.0 - extGz / 400000.0;
		sprintf(strVal, "%.5f", fVal);
		cmdContent.param[0] = strVal;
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

uint8_t Cmd_GE_Restore(void)
{
	return 1;
}

/*
 * get sensitivity
 */
uint8_t Cmd_GN(Cmd_Contentdpe_t cmdContent)
{
	if (cmdContent.paramCount == 0)
	{	
		fVal = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 2000000.0 - extGz / 2000000.0;
		sprintf(strVal, "%.5f", fVal);
		cmdContent.param[0] = strVal;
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

uint8_t Cmd_GN_Restore(void)
{
	return 1;
}

/*
 * zero
 */
uint8_t Cmd_GZ(Cmd_Contentdpe_t cmdContent)
{
	long temp = 0;
	if (cmdContent.paramCount == 0)
	{	
		// clearVal = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M);
		temp = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M);
		if((temp < 200000) && (temp > -200000))
		{
			extGz = temp;
			pe_set_long(VAR_GZ, extGz);
			Serial_Send_OkCmd(cmdContent);
		}
		else
		{
			cmdContent.param[0] = "ERR";
			cmdContent.param[1] = "CLR";
			cmdContent.paramCount = 2;
			Serial_Send_Cmd(cmdContent);
		}
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_GZ_Restore(void)
{
	pe_set_long(VAR_GZ, GZ_DEFAULT);
//	extGz = GZ_DEFAULT;
	return 1;
}

long Cmd_Get_GZ(void)
{
	return extGz;
}

void sendData(void)
{
//	tmpContent.paramCount = 0;
	x_itoa(Cmd_Get_MA(), strAddr, 10);
	tmpContent.addr = strAddr;
	switch(Cmd_Get_GC())
	{
		case 0:
		{
			tmpContent.name = "GM";
			Cmd_GM(tmpContent);
			break;
		}
		case 1:
		{
			tmpContent.name = "GS";
			Cmd_GS(tmpContent);
			break;
		}
		case 2:
		{
			tmpContent.name = "GE";
			Cmd_GE(tmpContent);
			break;
		}
		case 3:
		{
			tmpContent.name = "GN";
			Cmd_GN(tmpContent);
			break;
		}
	}
}

//uint8_t Cmd_Time_Data_Send(void)
//{
//	if(timeSendFlag == 1)
//	{
//		sendData();
//		timeSendFlag = 0;
//	}
//	return 1;
//}

uint8_t TimeDataSendHandle(uint32_t interval)
{
	if((Cmd_Get_GT() == 1) && (Cmd_Get_GD() == 0))
	{
		if(interval > 10000)
		{
			return 1;
		}
		switch(Cmd_Get_GF())
		{
			case 0:
			{	
				// 1hz 1000 / 1 / 0.02 = 50000
				if(interval == 10000)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 1:
			{	
				// 5hz 1000 / 5 / 0.02 = 10000
				if(interval == 2000)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 2:
			{	
				// 10hz
				if(interval == 1000)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 3:
			{	
				// 50hz
				if(interval == 200)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 4:
			{	
				// 100hz
				if(interval == 100)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 5:
			{	
				// 200hz
				if(interval == 50)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 6:
			{	
				// 400hz
				// 5 * 0.5 = 2.5
				// 1000 / 
				if(interval == 25)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
			case 7:
			{	
				// 500hz
				if(interval == 20)
				{
					sendData();
//					timeSendFlag = 1;
					return 1;
				}
				break;
			}
		}
	}
	else
	{
		if(interval == 1111)
		{
			return 1;
		}
	}
	return 0;
}
