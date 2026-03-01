#include "cmd_ads.h"
#include "ascii_pro.h"
#include "pro_env.h"
#include "util.h"
#include "serial.h"
#include <stdlib.h>
#include "cmd_base.h"

static uint8_t AG_DEFAULT = 7;
static uint8_t AP_DEFAULT = 0;
static uint8_t AC_DEFAULT = 24;
static uint8_t AT_DEFAULT = 1;
static uint8_t AF_DEFAULT = 0;

#define VAR_AG "xp_ag"
#define VAR_AP "xp_ap"
#define VAR_AC "xp_cmd_ac"
#define VAR_AT "xp_at"
#define VAR_AF "xp_af"

/*
 * set gain
 */
uint8_t Cmd_Get_AG(void)
{
	char tmp = pe_get_char(VAR_AG);
	if(tmp >= 8)
	{
		Cmd_AG_Restore();
		tmp = AG_DEFAULT;		
	}
	return tmp;
}

uint8_t Cmd_AG(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_AG, 0, 7);
}

uint8_t Cmd_AG_Restore(void)
{
	pe_set_char(VAR_AG, AG_DEFAULT);
	return 1;
}

/*
 * set polarity
 */
uint8_t Cmd_Get_AP(void)
{
	char tmp = pe_get_char(VAR_AP);
	if(tmp >= 2)
	{
		Cmd_AP_Restore();
		tmp = AP_DEFAULT;		
	}
	return tmp;
}

uint8_t Cmd_AP(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_AP, 0, 1);
}

uint8_t Cmd_AP_Restore(void)
{
	pe_set_char(VAR_AP, AP_DEFAULT);
	return 1;
}

/*
 * set convertion
 */
int Cmd_Get_AC(void)
{
	int tmp =  pe_get_int(VAR_AC);
	
//	if(tmp >= 1024 || tmp < 1)
//	{
//		Cmd_AC_Restore();
//		tmp = AC_DEFAULT;		
//	}
	return tmp;
}

uint8_t Cmd_AC(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Int(cmdContent, VAR_AC, 1, 1023);
}

uint8_t Cmd_AC_Restore(void)
{
	pe_set_int(VAR_AC, AC_DEFAULT);
	return 1;
}

/*
 * set jili
 */
uint8_t Cmd_Get_AT(void)
{
	uint8_t tmp =  pe_get_char(VAR_AT);
	
	if(tmp >= 2)
	{
		Cmd_AC_Restore();
		tmp = AT_DEFAULT;		
	}
	return tmp;
}

uint8_t Cmd_AT(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_AT, 0, 1);
}

uint8_t Cmd_AT_Restore(void)
{
	pe_set_char(VAR_AT, AT_DEFAULT);
	return 1;
}

/*
 * set filter
 */
uint8_t Cmd_Get_AF(void)
{
	uint8_t tmp =  pe_get_char(VAR_AF);
	
	if(tmp >= 2)
	{
		Cmd_AF_Restore();
		tmp = AF_DEFAULT;		
	}
	return tmp;
}

uint8_t Cmd_AF(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm(cmdContent, VAR_AF, 0, 1);
}

uint8_t Cmd_AF_Restore(void)
{
	pe_set_char(VAR_AF, AF_DEFAULT);
	return 1;
}

/*
 * get temp
 */
uint8_t Cmd_AE(Cmd_Contentdpe_t cmdContent)
{
	return 1;
}

uint8_t Cmd_AE_Restore(void)
{
	return 1;
}
