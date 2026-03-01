/****************************************************
 * author: xue
 * version: v1.0.2
 * modify:
 *     1. add weightplatforms cmd
 *     2. add filters cmd
 * refrence:
 *     1. 
 ***************************************************/
#include "ascii_pro.h"
#include "cmd_measures.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "serial.h"
#include "util.h"
#include "cmd_systems.h"
#include "cmd_ads.h"
#include "log_usart.h"
#include "cmd_getvalues.h"
#include "cmd_calibrations.h"
#include "cmd_weightplatforms.h"
#include "cmd_filters.h"

// 4 + 6 + 6 + 10 + 15 + 3 + 1
static Cmd_Typedpe_t CmdList[] =
{
	{ "M", "MA", "", &Cmd_MA, &Cmd_MA_Restore },
	{ "M", "MB", "", &Cmd_MB, &Cmd_MB_Restore },
	{ "M", "MF", "", &Cmd_MF, &Cmd_MF_Restore },
	{ "M", "MP", "", &Cmd_MP, &Cmd_MP_Restore },

	{ "S", "SV", "", &Cmd_SV, &Cmd_SV_Restore },
	{ "S", "SI", "", &Cmd_SI, &Cmd_SI_Restore },
	{ "S", "SC", "", &Cmd_SC, &Cmd_SC_Restore },
	{ "S", "SR", "", &Cmd_SR, &Cmd_SR_Restore },
	{ "S", "SL", "", &Cmd_SL, &Cmd_SL_Restore },
	{ "S", "SE", "", &Cmd_SE, &Cmd_SE_Restore },

	{ "A", "AG", "", &Cmd_AG, &Cmd_AG_Restore },
	{ "A", "AP", "", &Cmd_AP, &Cmd_AP_Restore },
	{ "A", "AC", "", &Cmd_AC, &Cmd_AC_Restore },
	{ "A", "AT", "", &Cmd_AT, &Cmd_AT_Restore },
	{ "A", "AF", "", &Cmd_AF, &Cmd_AF_Restore },
	{ "A", "AE", "", &Cmd_AE, &Cmd_AE_Restore },
	
	{ "G", "GT", "", &Cmd_GT, &Cmd_GT_Restore },
	{ "G", "GC", "", &Cmd_GC, &Cmd_GC_Restore },
	{ "G", "GD", "", &Cmd_GD, &Cmd_GD_Restore },
	{ "G", "GF", "", &Cmd_GF, &Cmd_GF_Restore },
	{ "G", "GV", "", &Cmd_GV, &Cmd_GV_Restore },
	{ "G", "GM", "", &Cmd_GM, &Cmd_GM_Restore },
	{ "G", "GS", "", &Cmd_GS, &Cmd_GS_Restore },
	{ "G", "GE", "", &Cmd_GE, &Cmd_GE_Restore },
	{ "G", "GN", "", &Cmd_GN, &Cmd_GN_Restore },
	{ "G", "GZ", "", &Cmd_GZ, &Cmd_GZ_Restore },

	{ "C", "CT", "", &Cmd_CT, &Cmd_CT_Restore },
	{ "C", "CZ", "", &Cmd_CZ, &Cmd_CZ_Restore },
	{ "C", "CF", "", &Cmd_CF, &Cmd_CF_Restore },
	{ "C", "CN", "", &Cmd_CN, &Cmd_CN_Restore },
	{ "C", "CU", "", &Cmd_CU, &Cmd_CU_Restore },
	{ "C", "CS", "", &Cmd_CS, &Cmd_CS_Restore },
	{ "C", "CP", "", &Cmd_CP, &Cmd_CP_Restore },
	{ "C", "CE", "", &Cmd_CE, &Cmd_CE_Restore },
	{ "C", "CM", "", &Cmd_CM, &Cmd_CM_Restore },
	{ "C", "CR", "", &Cmd_CR, &Cmd_CR_Restore },
	{ "C", "CI", "", &Cmd_CI, &Cmd_CI_Restore },
	{ "C", "CD", "", &Cmd_CD, &Cmd_CD_Restore },
	{ "C", "CO", "", &Cmd_CO, &Cmd_CO_Restore },
	{ "C", "CK", "", &Cmd_CK, &Cmd_CK_Restore },
	{ "C", "CA", "", &Cmd_CA, &Cmd_CA_Restore },
	
	{ "P", "PG", "", &Cmd_PG, &Cmd_PG_Restore },
	{ "P", "PN", "", &Cmd_PN, &Cmd_PN_Restore },
	{ "P", "PT", "", &Cmd_PT, &Cmd_PT_Restore },
	
	{ "F", "FC", "", &Cmd_FC, &Cmd_FC_Restore },
};

static uint16_t CmdLength = 45;

static Cmd_Contentdpe_t cmdContent;

int cmdAddr = 0;
uint8_t isExistCmd = 0;
char tmpAddr[4];

uint8_t Ascii_Handler_Cmd(void* pcBuff, uint16_t len)
{
	uint8_t paraseCount = 0;
	uint16_t cmdi = 0;

	// 清除字符串内容
	cmdContent.addr = "";
	cmdContent.name = "";
	cmdContent.paramCount = 0;

	// 1. 字符串分割
	char* token = strtok(pcBuff, " ");

	while (token != NULL)
	{
		/* While there are tokens in "string" */
		if (paraseCount == 0)
		{
			cmdContent.addr = token;
		}
		else if (paraseCount == 1)
		{
			cmdContent.name = token;
		}
		else {
			/* 有问题 */
			if (cmdContent.paramCount == CMD_MAX_PARM_COUNT)
			{
				return 1;
			}
			cmdContent.param[cmdContent.paramCount] = token;
			cmdContent.paramCount++;
		}
		/* Get next token: */
		token = strtok(NULL, " ");
		paraseCount++;
	}
	// 2. 检查地址是否存在，是否为当前处理
	// 非地址处理
	//Log_Str(LOG_LVL_DEBUG, "add handler:");
	cmdAddr = atoi(cmdContent.addr);
	if (cmdAddr == 0 && (IsAllChar(cmdContent.addr, '0') == 0))
	{
		cmdContent.param[0] = "ER";
		cmdContent.param[1] = "ADDR";
		cmdContent.paramCount = 2;
		Serial_Send_Cmd(cmdContent);
		return 0;
	}
	// 非当前地址的命令不进行处理
	else if (cmdAddr < 0 || cmdAddr > 254)
	{
		cmdContent.param[0] = "ER";
		cmdContent.param[1] = "ADDR";
		cmdContent.paramCount = 2;
		Serial_Send_Cmd(cmdContent);
		return 0;
	}
	// 若为广播地址，设置地址为模块地址
	else if(cmdAddr == 0)
	{
		 x_itoa(Cmd_Get_MA(), tmpAddr, 10);
		 cmdContent.addr = tmpAddr;
	}
	else if(cmdAddr != Cmd_Get_MA())
	{
		 return 1;
	}
	//Log_Str(LOG_LVL_DEBUG, "add comp:");
	// 3. 小写转大写
	cmdContent.name = Str2Upper(cmdContent.name);

	// 4. 解析命令
	// strcmp比较字符串
	isExistCmd = 0;
	for (cmdi = 0; cmdi < CmdLength; cmdi++)
	{
		// 相等返回0
		if (strcmp(cmdContent.name, CmdList[cmdi].pcCmdStr) == 0)
		{
			isExistCmd = 1;
			break;
		}
	}
	// 不存在命令
	if (isExistCmd == 0)
	{
		cmdContent.param[0] = "ER";
		cmdContent.param[1] = "NCMD";
		cmdContent.paramCount = 2;
		Serial_Send_Cmd(cmdContent);
		return 0;
	}
	// 6. 处理命令
	if (cmdi < CmdLength)
	{
		return CmdList[cmdi].pxCmdHook(cmdContent);
	}
	return 1;
}

uint8_t Ascii_Restore_Cmd(void)
{
	uint8_t result = 1;
	uint8_t cmdi = 0;
	for (cmdi = 0; cmdi < CmdLength; cmdi++)
	{
		result &= CmdList[cmdi].pxCmdRestore();
	}
	return 1;
}
