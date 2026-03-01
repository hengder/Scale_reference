#include "serial.h"
#include "stdio.h"

char tMsg[100];
uint8_t tParm = 0;

void Serial_USART_Init(uint32_t ulBaudRate)
{}

void Serial_Send_Data(uint8_t* data, uint8_t length)
{

}

void Serial_Send_Cmd(Cmd_Contentdpe_t msg)
{
	memset(tMsg, 0, sizeof(tMsg));

	strcat(tMsg, msg.addr);
	strcat(tMsg, " ");
	strcat(tMsg, msg.name);
	
	tParm = 0;
	while (tParm < msg.paramCount)
	{
		strcat(tMsg, " ");
		strcat(tMsg, msg.param[tParm]);
		tParm++;
	}
	
	printf("%s\r\n", tMsg);
}

void Serial_Send_OkCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "OK";
	cmdContent.paramCount = 1;
	Serial_Send_Cmd(cmdContent);
}

void Serial_Send_ParaErrorCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "ERR";
	cmdContent.param[1] = "PAR";
	cmdContent.paramCount = 2;
	Serial_Send_Cmd(cmdContent);
}

void Serial_Send_UnknowErrorCmd(Cmd_Contentdpe_t cmdContent)
{
	cmdContent.param[0] = "ERR";
	cmdContent.param[1] = "UND";
	cmdContent.paramCount = 2;
	Serial_Send_Cmd(cmdContent);
}
