/****************************************************
 * author: xue
 * version: v1.0.0
 * modify:
 *     1. 
 * refrence:
 *     1. 
 ***************************************************/
#include "cmd_measures.h"
#include "serial.h"
#include "log_usart.h"
#include "util.h"
#include <stdlib.h>
#include "pro_env.h"
#include "cmd_base.h"

static uint8_t MA_DEFAULT = 1;
static uint8_t MB_DEFAULT = 3;
static uint8_t MF_DEFAULT = 0;
static uint8_t MP_DEFAULT = 0;

#define VAR_MA "xp_ma"
#define VAR_MB "xp_mb"
#define VAR_MF "xp_mf"
#define VAR_MP "xp_mp"

/*
 * 产品通信地址
 */
uint8_t Cmd_MA(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_MA, 1, 254);
}

uint8_t Cmd_MA_Restore(void)
{
	pe_set_char(VAR_MA, MA_DEFAULT);
	return 1;
}


uint8_t Cmd_Get_MA(void)
{
	uint8_t tma = pe_get_char(VAR_MA);
	return tma;
}

/*
 * 通信的波特率
 */
uint8_t Cmd_MB(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_MB, 0, 8);
}

uint8_t Cmd_MB_Restore(void)
{
	pe_set_char(VAR_MB, MB_DEFAULT);
	return 1;
}

uint8_t Cmd_Get_MB(void)
{
	uint8_t tmb = pe_get_char(VAR_MB);
	if(tmb >= 9)
	{
		tmb = MB_DEFAULT;
	}
	return tmb;
}

/*
 * 通信的数据帧格式
 */
uint8_t Cmd_MF(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_MF, 0, 3);
}

uint8_t Cmd_MF_Restore(void)
{
	pe_set_char(VAR_MF, MF_DEFAULT);
	return 1;
}

/*
 * 产品的通信数据帧格式
 */
uint8_t Cmd_Get_MF(void)
{
	uint8_t tmf = pe_get_char(VAR_MF);
	if(tmf >= 4)
	{
		tmf = MF_DEFAULT;
	}
	return tmf;
}


/*
 * 通信的协议类型
 */
uint8_t Cmd_MP(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_MP, 0, 1);
}

uint8_t Cmd_MP_Restore(void)
{
	pe_set_char(VAR_MP, MP_DEFAULT);
	return 1;
}

/*
 * 产品的协议类型
 */
uint8_t Cmd_Get_MP(void)
{
	uint8_t tmp = pe_get_char(VAR_MP);
	if(tmp >= 2)
	{
		tmp = MP_DEFAULT;
	}
	return tmp;
}
