/****************************************************
 * author: xue
 * version: v1.0.0
 * modify:
 *     1. add handler
 * refrence:
 *     1. 
 ***************************************************/
 #include "cmd_filters.h"
 #include "pro_env.h"
 #include "serial.h"
 #include "cmd_base.h"
 
 static int FC_DEFAULT = 10;
 
 #define VAR_FC "xp_fc"
 
 static int extFcValue = 0;
 
 uint8_t Cmd_Filters_Init(void)
 {
	 extFcValue = pe_get_int(VAR_FC);
	 return 1;
 }

/*set fliter count*/
uint8_t Cmd_FC(Cmd_Contentdpe_t cmdContent)
{
	return Cmd_Single_Parm_Int_Set(cmdContent, VAR_FC, 10, 200, &extFcValue);
}

uint8_t Cmd_FC_Restore(void)
{
	pe_set_int(VAR_FC, FC_DEFAULT);
	return 1;
}

int Cmd_Get_FC(void)
{
	return extFcValue;
}

