#include "ad_values.h"
#include "queue.h"
#include <stdio.h>
#include "cmd_ads.h"

uint32_t m_Temp;
uint32_t m_channel34;
unsigned long m_sum;

// https://blog.csdn.net/weixin_44061521/article/details/113355528

static uint8_t acGain = 0;
static uint8_t acAp = 0;
//double tempValue = 0.0;

uint8_t Ad_Values_Init(void)
{
	Queue_Init();
	switch(Cmd_Get_AG())
	{
		case 0:
			acGain = 1;
			break;
		case 1:
		case 2:
		case 3:
			acGain = 8;
			break;
		case 4:
			acGain = 16;
			break;
		case 5:
			acGain = 32;
			break;
		case 6:
			acGain = 64;
			break;
		default:
			acGain = 128;
			break;
	}
//	printf("%d", acGain);
	acAp = Cmd_Get_AP();
	
	return 1;
}

void Ad_Add_Temperature(uint8_t ad, uint32_t temp)
{
	m_Temp = temp;
}

void Ad_Add_Value(uint8_t ad, uint8_t channel, uint32_t value)
{
	// 进行均值滤波
	m_sum += value;
	if (Queue_IsFull() == 1)
	{
		m_sum -= Queue_Pop();
	}
	Queue_Push(value);
	if(acAp == 1)
	{
		// 1000 * 1000000 * 2.5 / 16777216 = 149.0116119385
		// m_channel34 = (uint32_t)((m_sum / 16777216.0) * 2.5 / acAp * 1000.0 * 1000000 / Queue_Size() + 0.5);
		m_channel34 = m_sum / Queue_Size() / 16777216.0 * 500 /  acGain * 2000000 + 0.5;
	}
	else
	{
		// 1000 * 1000000 * 2.5 / 8388608 = 298.02322387695
		// m_channel34 = (uint32_t)((m_sum / 8388608.0 - 1) * 2.5 / acAp * 1000.0 * 1000000 / Queue_Size() + 0.5);
		// tempValue = (m_sum * 1.0 / Queue_Size() - 1) * 2.5 / 128 * 1000.0;
		// m_channel34 = (uint32_t)(m_sum * 1.0 / Queue_Size() + 0.5);
		m_channel34 = (m_sum / Queue_Size() / 8388608.0 - 1) * 500.0 / acGain * 2000000 + 0.5;
	}
	
}

uint32_t Ad_Get_Temperature(uint8_t ad)
{
    return m_Temp;
}

uint32_t Ad_Get_Value(uint8_t ad, uint8_t channel)
{
	return m_channel34;
}
