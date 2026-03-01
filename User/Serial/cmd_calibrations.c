/****************************************************
 * author: xue
 * version: v1.0.2
 * modify:
 *     1. update lock handler
 *     2. update zero handler
 *     3. update mlc handler
 * refrence:
 *     1. 
 ***************************************************/
#include "cmd_calibrations.h"
#include "serial.h"
//#include "log_usart.h"
#include "util.h"
#include <stdlib.h>
#include "pro_env.h"
#include "cmd_base.h"
#include "ad_values.h"
#include "AD7195.h"
#include "delay.h"
#include <stdio.h>
#include "cmd_systems.h"
#include "cmd_getvalues.h"


static uint8_t CT_DEFAULT = 0;
static long CZ_DEFAULT = 0;
static long CF_DEFAULT = 200000;
static long CF_ME_DEFAULT = 200000;
// static uint8_t CN_DEFAULT = 0;
static uint8_t CU_DEFAULT = 2;
//static uint8_t CS_DEFAULT = 0;
static uint8_t CP_DEFAULT = 3;
static int CE_DEFAULT = 0;
//static uint8_t CM_DEFAULT = 0;
static uint8_t CR_DEFAULT = 0;
static long CI_DEFAULT = -999999;
//static uint8_t CD_DEFAULT = 0;
static uint8_t CO_DEFAULT = 0;
static uint8_t CK_DEFAULT = 0;
static uint8_t CA_DEFAULT = 0;

#define VAR_CT "xp_ct"
#define VAR_CZ "xp_cz"
#define VAR_CN_MV "xp_cn_mv"
#define VAR_CN_ME "xp_cn_me"
#define VAR_CF "xp_cf"
#define VAR_CF_ME "xp_cf_me"
#define VAR_CU "xp_cu"
#define VAR_CS "xp_cs"
#define VAR_CP "xp_cp"
#define VAR_CE "xp_ce"
#define VAR_CM "xp_cm"
#define VAR_CR "xp_cr"
#define VAR_CI "xp_ci"
#define VAR_CD "xp_cd"
#define VAR_CO "xp_co"
#define VAR_CK "xp_ck"
#define VAR_CA "xp_ca"

#define LINEAR_COUNT 10

#define MAX_C_VALUE 999999
#define MIN_C_VALUE -999999
#define MAX_MV_VALUE 400000
#define MIN_MV_VALUE -400000

long zeroValue;
long fullValue;
long fullMeValue;
static long extZeroValue;
static long extFullValue;
static long extFullMeValue;
long linearValues[LINEAR_COUNT] = {0};
long linearMvValues[LINEAR_COUNT] = {0};
static long extLinearValues[LINEAR_COUNT] = {0};
static long extLinearMvValues[LINEAR_COUNT] = {0};
char cmdParam1Buffer[14] = {0};
char cmdParam2Buffer[14] = {0};
long cmmValues[3] = { 999999, 0, 0}; 
static long extCmmValues[3] = { 999999, 0, 0};
char cddValues[3] = {0};
static char extCddValues[3] = {0};
uint8_t startCalbration = 0;
uint32_t saveValueFlag = 0;
char ctValue = 0;
static char extCtValue = 0;
char cuValue = 5;
static char extCuValue = 0;
char cpValue = 0;
static char extCpValue;
char crValue = 0;
static char extCrValue = 0;
long ciValue = 0;
static long extCiValue = 0;

int arrIndex = 0;
double tmpValue = 0.0;

void Cmd_Calibration_Init(void)
{
	extCtValue = pe_get_char(VAR_CT);
	extZeroValue = pe_get_long(VAR_CZ);
	extFullValue = pe_get_long(VAR_CF);
	extFullMeValue = pe_get_long(VAR_CF_ME);
	
	for(arrIndex = 0; arrIndex < LINEAR_COUNT; arrIndex++)
	{
		sprintf(cmdParam1Buffer, "%s%d", VAR_CN_MV, arrIndex);
		extLinearMvValues[arrIndex] = pe_get_long(cmdParam1Buffer);
	}
	for(arrIndex = 0; arrIndex < LINEAR_COUNT; arrIndex++)
	{		
	    sprintf(cmdParam1Buffer, "%s%d", VAR_CN_ME, arrIndex);
		extLinearValues[arrIndex] = pe_get_long(cmdParam1Buffer);
	}
	
	extCuValue = pe_get_char(VAR_CU);
	
	extCpValue = pe_get_char(VAR_CP);
	
	for(arrIndex = 0; arrIndex < 3; arrIndex++)
	{
		sprintf(cmdParam1Buffer, "%s%d", VAR_CM, arrIndex);
		extCmmValues[arrIndex] = pe_get_long(cmdParam1Buffer);
	}
	
	extCrValue = pe_get_char(VAR_CR);
	
	extCiValue = pe_get_long(VAR_CI);
	
	for(arrIndex = 0; arrIndex < 3; arrIndex++)
	{
		sprintf(cmdParam1Buffer, "%s%d", VAR_CD, arrIndex);
		extCddValues[arrIndex] = pe_get_char(cmdParam1Buffer);
	}
}

void Send_NCalCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "ERR";
	cmdContent.param[1] = "NSC";
	cmdContent.paramCount = 2;
	Serial_Send_Cmd(cmdContent);
}

/*
 * set calibration type
 */
uint8_t Cmd_CT(Cmd_Contentdpe_t cmdContent)
{
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(Cmd_Get_CT(), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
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
		if (tv >= 0 && tv <= 1)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (startCalbration == 1)
			{
				if(Cmd_Get_CT() != tv)
				{
					ctValue = (char)tv;
					saveValueFlag |= 0x01;
				}
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			else
			{
				Send_NCalCmd(cmdContent);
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

uint8_t Cmd_CT_Restore(void)
{
	pe_set_char(VAR_CT, CT_DEFAULT);
	return 1;
}

uint8_t Cmd_Get_CT(void)
{
	return extCtValue;
}

/*
 * set calibration zero value
 */
uint8_t Cmd_CZ(Cmd_Contentdpe_t cmdContent)
{
	long adValue = 0;
	if (cmdContent.paramCount == 0)
	{	
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		if(startCalbration == 1)
		{
			tmpValue = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 20.0 - Cmd_Get_GZ() / 20.0;
			adValue = (long)tmpValue;
			if(adValue != Cmd_Get_CZ())
			{
				zeroValue = adValue;
				saveValueFlag |= 0x02;
			}
			Serial_Send_OkCmd(cmdContent);
			return 2;
		}
		else
		{
			Send_NCalCmd(cmdContent);
			return 0;
		}		
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
}

uint8_t Cmd_CZ_Restore(void)
{
	pe_set_long(VAR_CZ, CZ_DEFAULT);
	return 1;
}

long Cmd_Get_CZ(void)
{
	return extZeroValue;
}

/*
 * set calibration full value
 */
uint8_t Cmd_CF(Cmd_Contentdpe_t cmdContent)
{
	long tv = 0;
	long cf = 0;
	if (cmdContent.paramCount == 0)
	{	
		x_ltoa(Cmd_Get_CF_ME(), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else if(cmdContent.paramCount == 1)
	{
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		tv = atol(cmdContent.param[0]);
		if(tv >= MIN_C_VALUE && tv <= MAX_C_VALUE)
		{
			if(startCalbration == 1)
			{
				if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
				{
					Serial_Send_ParaErrorCmd(cmdContent);
					return 0;
				}
				tmpValue = Ad_Get_Value(0, AD7195_CH_AIN3P_AIN4M) / 20.0 - Cmd_Get_GZ() / 20.0;
				cf = (long)tmpValue;
				if(cf != Cmd_Get_CF_MV() &&
					tv != Cmd_Get_CF_ME())
				{
					fullValue = cf;
					fullMeValue = tv;
					saveValueFlag |= 0x04;
				}
				
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			else
			{
				Send_NCalCmd(cmdContent);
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

uint8_t Cmd_CF_Restore(void)
{
	pe_set_long(VAR_CF, CF_DEFAULT);
	pe_set_long(VAR_CF_ME, CF_ME_DEFAULT);
	fullValue = CF_DEFAULT;
	fullMeValue = CF_ME_DEFAULT;
	return 1;
}

long Cmd_Get_CF_MV(void)
{
	return extFullValue;
}

long Cmd_Get_CF_ME(void)
{
	return extFullMeValue;
}

/*
 * set linear calibration point
 */
uint8_t Cmd_CN(Cmd_Contentdpe_t cmdContent)
{
	int lnn = 0, mvv = 0, mee = 0;
	if (cmdContent.paramCount == 3)
	{	
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		lnn = atoi(cmdContent.param[0]);
		if(lnn >= 0 && lnn < LINEAR_COUNT)
		{
			if (lnn == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			mvv = atoi(cmdContent.param[1]);
			if(mvv >= MIN_MV_VALUE && mvv <= MAX_MV_VALUE)
			{
				if (mvv == 0 && !IsAllChar(cmdContent.param[1], '0'))
				{
					Serial_Send_ParaErrorCmd(cmdContent);
					return 0;
				}
				mee = atoi(cmdContent.param[2]);
				if(mee >= MIN_C_VALUE && mee <= MAX_C_VALUE)
				{
					 if (mee == 0 && !IsAllChar(cmdContent.param[2], '0'))
					 {
						 Serial_Send_ParaErrorCmd(cmdContent);
						 return 0;
					 }
					 if(startCalbration == 1)
					 {
							linearValues[lnn] = mee;
							linearMvValues[lnn] = mvv;
							saveValueFlag |= 0x08;
							Serial_Send_OkCmd(cmdContent);
						  return 2;
					 }
					 else
					 {
							Send_NCalCmd(cmdContent);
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
		}
		else
		{
			Serial_Send_ParaErrorCmd(cmdContent);
			return 0;
		}
	} else if(cmdContent.paramCount == 1)
	{
		lnn = atoi(cmdContent.param[0]);
		if(lnn >= 0 && lnn < LINEAR_COUNT)
		{
			if (lnn == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			Cmd_Get_CN_ME();
			Cmd_Get_CN_MV();
			x_ltoa(extLinearMvValues[lnn], cmdParam1Buffer, 10);
			cmdContent.param[1] = cmdParam1Buffer;
			
			x_ltoa(extLinearValues[lnn], cmdParam2Buffer, 10);
			cmdContent.param[2] = cmdParam2Buffer;
			cmdContent.paramCount = 3;
			Serial_Send_Cmd(cmdContent);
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

uint8_t Cmd_CN_Restore(void)
{
//	linearMvValues = {0};
//	linearValues = {0};
//	memset(linearMvValues, 0, LINEAR_COUNT * sizeof(long));
//	memset(linearValues, 0, LINEAR_COUNT * sizeof(long));
//	linearMvValues[1] = 200000;
//	linearValues[1] = 200000;
//	pe_set_long_array(VAR_CN_MV, linearMvValues, LINEAR_COUNT);
//	pe_set_long_array(VAR_CN_ME, linearValues, LINEAR_COUNT);
	for(arrIndex = 0; arrIndex < LINEAR_COUNT; arrIndex++)
	{
		linearMvValues[arrIndex] = 0;
		linearValues[arrIndex] = 0;
	}
	linearMvValues[1] = 200000;
	linearValues[1] = 200000;
	for(arrIndex = 0; arrIndex < LINEAR_COUNT; arrIndex++)
	{
		sprintf(cmdParam1Buffer, "%s%d", VAR_CN_MV, arrIndex);
		pe_set_long(cmdParam1Buffer, linearMvValues[arrIndex]);
		
//	  sprintf(cmdParam1Buffer, "%s%d", VAR_CN_ME, arrIndex);
//		pe_set_long(cmdParam1Buffer, linearValues[arrIndex]);
	}
	for(arrIndex = 0; arrIndex < LINEAR_COUNT; arrIndex++)
	{		
	  sprintf(cmdParam1Buffer, "%s%d", VAR_CN_ME, arrIndex);
		pe_set_long(cmdParam1Buffer, linearValues[arrIndex]);
	}
	return 1;
}

long* Cmd_Get_CN_MV(void)
{
	//pe_get_long_array(VAR_CN_MV, extLinearMvValues);
	
	return extLinearMvValues;
}

long* Cmd_Get_CN_ME(void)
{
	//pe_get_long_array(VAR_CN_MV, extLinearValues);
	
	return extLinearValues;
}

/*
 * set linear calibration number
 */
uint8_t Cmd_CU(Cmd_Contentdpe_t cmdContent)
{
	//return Cmd_Single_Parm(cmdContent, VAR_CU, 2, 20);
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(Cmd_Get_CU(), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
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
		if (tv >= 2 && tv <= 20)
		{
			if (startCalbration == 1)
			{
				if(Cmd_Get_CU() != tv)
				{
					cuValue = (char)tv;
					saveValueFlag |= 0x10;
				}
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			else
			{
				Send_NCalCmd(cmdContent);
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

uint8_t Cmd_CU_Restore(void)
{
	pe_set_char(VAR_CU, CU_DEFAULT);
	return 1;
}

uint8_t Cmd_Get_CU(void)
{
	return extCuValue;
}

/*
 * save calibration
 */
uint8_t Cmd_CS(Cmd_Contentdpe_t cmdContent)
{
	int tce = 0;
	if (cmdContent.paramCount == 0)
	{	
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		if(startCalbration == 0)
		{
			Send_NCalCmd(cmdContent);
			return 0;
		}
		tce = (pe_get_int(VAR_CE));
		if((saveValueFlag & 0x01) == 0x01)
		{
			pe_set_char(VAR_CT, ctValue);
			extCtValue = ctValue;
		}
		if((saveValueFlag & 0x02) == 0x02)
		{
			pe_set_long(VAR_CZ, zeroValue);
			extZeroValue = zeroValue;
		}
		if((saveValueFlag & 0x04) == 0x04)
		{
			pe_set_long(VAR_CF, fullValue);
			extFullValue = fullValue;
			pe_set_long(VAR_CF_ME, fullMeValue);
			extFullMeValue = fullMeValue;
		}
		if((saveValueFlag & 0x08) == 0x08)
		{
			//pe_set_long_array(VAR_CN_MV, linearMvValues, LINEAR_COUNT);
			//pe_set_long_array(VAR_CN_ME, linearValues, LINEAR_COUNT);
			Cmd_Get_CN_ME();
			Cmd_Get_CN_MV();
			for(arrIndex = 0; arrIndex < LINEAR_COUNT; arrIndex++)
			{
				if(extLinearMvValues[arrIndex] != linearMvValues[arrIndex])
				{
					 extLinearMvValues[arrIndex] = linearMvValues[arrIndex];
					 sprintf(cmdParam1Buffer, "%s%d", VAR_CN_MV, arrIndex);
					 pe_set_long(cmdParam1Buffer, linearMvValues[arrIndex]);
				}
				if(extLinearValues[arrIndex] != linearValues[arrIndex])
				{
					 extLinearValues[arrIndex] = linearValues[arrIndex];
					 sprintf(cmdParam1Buffer, "%s%d", VAR_CN_ME, arrIndex);
					 pe_set_long(cmdParam1Buffer, linearValues[arrIndex]);
				}
			}
		}
		
		if((saveValueFlag & 0x10) == 0x10)
		{
			pe_set_char(VAR_CU, cuValue);
			extCuValue = cuValue;
		}
		if((saveValueFlag & 0x20) == 0x20)
		{
			pe_set_char(VAR_CP, cpValue);
			extCpValue = cpValue;
		}
		if((saveValueFlag & 0x40) == 0x40)
		{
			//pe_set_long_array(VAR_CM, cmmValues, 3);
			Cmd_Get_CM();
			for(arrIndex = 0; arrIndex < 3; arrIndex++)
			{
				if(cmmValues[arrIndex] != extCmmValues[arrIndex])
				{
					extCmmValues[arrIndex] = cmmValues[arrIndex];
					sprintf(cmdParam1Buffer, "%s%d", VAR_CM, arrIndex);
					pe_set_long(cmdParam1Buffer, cmmValues[arrIndex]);
				}
			}
		}
		if((saveValueFlag & 0x80) == 0x80)
		{
			pe_set_char(VAR_CR, crValue);
			extCrValue = crValue;
		}
		if((saveValueFlag & 0x100) == 0x100)
		{
			pe_set_long(VAR_CI, ciValue);
			extCiValue = ciValue;
		}
		if((saveValueFlag & 0x200) == 0x200)
		{
//			pe_set_char_array(VAR_CD, cddValues, 3);
			Cmd_Get_CD();
			for(arrIndex = 0; arrIndex < 3; arrIndex++)
			{
				if(cddValues[arrIndex] != extCddValues[arrIndex])
				{
					extCddValues[arrIndex] = cddValues[arrIndex];
					sprintf(cmdParam1Buffer, "%s%d", VAR_CD, arrIndex);
					pe_set_long(cmdParam1Buffer, cddValues[arrIndex]);
				}
			}
		}
		
		pe_set_int(VAR_CE, tce + 1);
		
		//ef_save_env();
		
		startCalbration = 0;
		saveValueFlag = 0;
		Serial_Send_OkCmd(cmdContent);
	}
	else
	{
		Serial_Send_ParaErrorCmd(cmdContent);
		return 0;
	}
	return 1;
}

uint8_t Cmd_CS_Restore(void)
{
	return 1;
}

/*
 * set float point pos
 */
uint8_t Cmd_CP(Cmd_Contentdpe_t cmdContent)
{
	//return Cmd_Single_Parm(cmdContent, VAR_CP, 0, 5);
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(Cmd_Get_CP(), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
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
		if (tv >= 0 && tv <= 5)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (startCalbration == 1)
			{
				if(Cmd_Get_CP() != tv)
				{
					cpValue = (char)tv;
					saveValueFlag |= 0x20;
				}
				
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			else
			{
				Send_NCalCmd(cmdContent);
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

uint8_t Cmd_CP_Restore(void)
{
	pe_set_char(VAR_CP, CP_DEFAULT);
	cpValue = CP_DEFAULT;
	return 1;
}

uint8_t Cmd_Get_CP(void)
{
	return extCpValue;
}

/*
 * get calibration num
 */
uint8_t Cmd_CE(Cmd_Contentdpe_t cmdContent)
{
	//return Cmd_Single_Parm_Int(cmdContent, VAR_CE, 0, 65535);
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(pe_get_int(VAR_CE), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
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
		if (tv == pe_get_int(VAR_CE))
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			startCalbration = 1;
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

uint8_t Cmd_CE_Restore(void)
{
	pe_set_int(VAR_CE, CE_DEFAULT);
	return 1;
}

/*
 * set mul application
 */
uint8_t Cmd_CM(Cmd_Contentdpe_t cmdContent)
{
	int lnn = 0, cmm = 0;
	if (cmdContent.paramCount == 2)
	{	
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		lnn = atoi(cmdContent.param[0]);
		if(lnn >= 0 && lnn < 3)
		{
			if (lnn == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			cmm = atoi(cmdContent.param[1]);
			if(cmm >= MIN_C_VALUE && cmm <= MAX_C_VALUE)
			{
				if (cmm == 0 && !IsAllChar(cmdContent.param[1], '0'))
				{
					Serial_Send_ParaErrorCmd(cmdContent);
					return 0;
				}
				if (startCalbration == 1)
				{
					cmmValues[lnn] = cmm;
					saveValueFlag |= 0x40;
					Serial_Send_OkCmd(cmdContent);
					return 2;
				}
				else
				{
					Send_NCalCmd(cmdContent);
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
	} 
	else if(cmdContent.paramCount == 1)
	{
		lnn = atoi(cmdContent.param[0]);
		if(lnn >= 0 && lnn < 3)
		{
			if (lnn == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			Cmd_Get_CM();
			x_itoa(extCmmValues[lnn], cmdParam1Buffer, 10);
			cmdContent.param[1] = cmdParam1Buffer;
			
			cmdContent.paramCount = 2;
			Serial_Send_Cmd(cmdContent);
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

uint8_t Cmd_CM_Restore(void)
{
//	memset(cmmValues, 0, 3 * sizeof(long));
//	cmmValues[0] = MAX_C_VALUE;
	for(arrIndex = 0; arrIndex < 3; arrIndex++)
	{
		cmmValues[arrIndex] = 0;
	}
	cmmValues[0] = MAX_C_VALUE;
//	pe_set_long_array(VAR_CM, cmmValues, 3);
	for(arrIndex = 0; arrIndex < 3; arrIndex++)
	{
		sprintf(cmdParam1Buffer, "%s%d", VAR_CM, arrIndex);
		pe_set_long(cmdParam1Buffer, cmmValues[arrIndex]);
	}
	return 1;
}

long* Cmd_Get_CM(void)
{
	//pe_get_long_array(VAR_CM, extCmmValues);
	
	return extCmmValues;
}

/*
 * start mul range/interval application
 */
uint8_t Cmd_CR(Cmd_Contentdpe_t cmdContent)
{
	//return Cmd_Single_Parm(cmdContent, VAR_CR, 0, 1);
	int tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_itoa(Cmd_Get_CR(), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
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
		if (tv >= 0 && tv <= 1)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (startCalbration == 1)
			{
				if(Cmd_Get_CR() != tv)
				{
					crValue = (char)tv;
					saveValueFlag |= 0x80;
				}
				
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			else
			{
				Send_NCalCmd(cmdContent);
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

uint8_t Cmd_CR_Restore(void)
{
	pe_set_char(VAR_CR, CR_DEFAULT);
	return 1;
}

uint8_t Cmd_Get_CR(void)
{
	return extCrValue;
}

/*
 * set min output value
 */
uint8_t Cmd_CI(Cmd_Contentdpe_t cmdContent)
{
	//return Cmd_Single_Parm_Int(cmdContent, VAR_CR, -999999, 0);
	long tv = 0;
	if (cmdContent.paramCount == 0)
	{
		x_ltoa(Cmd_Get_CI(), cmdParam1Buffer, 10);
		cmdContent.param[0] = cmdParam1Buffer;
		cmdContent.paramCount = 1;
		Serial_Send_Cmd(cmdContent);
	}
	else if (cmdContent.paramCount == 1)
	{
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		tv = atol(cmdContent.param[0]);
		if (tv >= MIN_C_VALUE && tv <= 0)
		{
			if (tv == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			if (startCalbration == 1)
			{
				if(Cmd_Get_CI() != tv)
				{
					ciValue = tv;
				  saveValueFlag |= 0x100;
				}
				
				Serial_Send_OkCmd(cmdContent);
				return 2;
			}
			else
			{
				Send_NCalCmd(cmdContent);
				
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

uint8_t Cmd_CI_Restore(void)
{
	pe_set_long(VAR_CI, CI_DEFAULT);
	return 1;
}

long Cmd_Get_CI(void)
{
	return extCiValue;
}

/*
 * set display step
 */
uint8_t Cmd_CD(Cmd_Contentdpe_t cmdContent)
{
	int lnn = 0, cdd = 0;
	if (cmdContent.paramCount == 2)
	{	
		if(Cmd_Get_SL() == 1)
		{	
			return Serial_Send_LockCmd(cmdContent);
		}
		lnn = atoi(cmdContent.param[0]);
		if(lnn >= 0 && lnn < 3)
		{
			if (lnn == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			cdd = atoi(cmdContent.param[1]);
			if(cdd > 0 && cdd <= 200)
			{
				if (startCalbration == 1)
				{
					cddValues[lnn] = (char)cdd;
					saveValueFlag |= 0x200;
					Serial_Send_OkCmd(cmdContent);
					return 2;
				}
				else
				{
					Send_NCalCmd(cmdContent);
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
	} else if(cmdContent.paramCount == 1)
	{
		lnn = atoi(cmdContent.param[0]);
		if(lnn >= 0 && lnn < 3)
		{
			if (lnn == 0 && !IsAllChar(cmdContent.param[0], '0'))
			{
				Serial_Send_ParaErrorCmd(cmdContent);
				return 0;
			}
			Cmd_Get_CD();
			x_itoa(extCddValues[lnn], cmdParam1Buffer, 10);
			cmdContent.param[1] = cmdParam1Buffer;
			
			cmdContent.paramCount = 2;
			Serial_Send_Cmd(cmdContent);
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

uint8_t Cmd_CD_Restore(void)
{
//	pe_set_char_array(VAR_CD, cddValues, 3);
	for(arrIndex = 0; arrIndex < 3; arrIndex++)
	{
		cddValues[arrIndex] = 0;
	}
	cddValues[arrIndex] = 1;
	for(arrIndex = 0; arrIndex < 3; arrIndex++)
	{
		sprintf(cmdParam1Buffer, "%s%d", VAR_CD, arrIndex);
		pe_set_char(cmdParam1Buffer, cddValues[arrIndex]);
	}
	return 1;
}

char* Cmd_Get_CD(void)
{
	//pe_get_char_array(VAR_CD, extCddValues);
	
	return extCddValues;
}

/*
 * set zero track
 */
uint8_t Cmd_CO(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_CO, 0, 1);
}

uint8_t Cmd_CO_Restore(void)
{
	pe_set_char(VAR_CO, CO_DEFAULT);
	return 1;
}

/*
 * set zero range
 */
uint8_t Cmd_CK(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Int(cmdContent, VAR_CK, 0, 999999);
}

uint8_t Cmd_CK_Restore(void)
{
	pe_set_int(VAR_CK, CK_DEFAULT);
	return 1;
}

/*
 * init zero range
 */
uint8_t Cmd_CA(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Int(cmdContent, VAR_CA, 0, 999999);
}

uint8_t Cmd_CA_Restore(void)
{
	pe_set_int(VAR_CA, CA_DEFAULT);
	return 1;
}
