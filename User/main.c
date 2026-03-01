/****************************************************
 * author: xue
 * version: v1.0.19
 * modify:
 *     1. delay.c 1
 *     2. serial.c 2
 *     3. cmd_systems.c 3
 *     4. serial.c 1
 *     5. cmd_base.c 1
 *     6. cmd_getvalues.c 3
 *     7. cmd_calibrations.c 2
 *     8. cmd_weightplatforms.c 1
 *     20210627 14
 *     9. cmd_weightplatforms.c 1
 *     10. ascii_pro.c 1
 *     11. cmd_filters.c 1
 *     12. ascii_pro.c 1
 *     13. queue.h 1
 *     20210704  19
 *     14. queue.h 1
 * refrence:
 *     1. 
 ***************************************************/
#include "stm32f10x.h"
#include "delay.h"
#include <stdio.h>
#include "log_usart.h"
#include "led.h"
#include "tim.h"
#include "serial.h"
#include "AD7195.h"
#include "ad_spi.h"
#include "serial_buffer_control.h"
#include "easyflash.h"
#include <stdlib.h>
#include "util.h"
#include "pro_env.h"
#include "ascii_pro.h"
#include "ad_values.h"
#include "tim10.h"
#include "cmd_ads.h"
#include "cmd_calibrations.h"
#include "cmd_getvalues.h"
#include <string.h>
#include "cmd_filters.h"

//static void test_env(void);

int main(void)
{
	  uint32_t result = 0;
		unsigned long status = 0;
//	  uint8_t rcount = 0;
	  char *c_old_boot_times, c_new_boot_times[11] = {0};
		uint32_t i_boot_times = NULL;
		char *c_bootloader;
		int i_bootloader = 0;		
//		char dataBu[20];
		
		Delay_Init();
		
		if (easyflash_init() == EF_NO_ERR) {
		//	  Log_Str(LOG_LVL_DEBUG, "EasyFlash初始化成功");
        /* test Env demo */
//        test_env();
			// get env -> set boot times
			c_old_boot_times = ef_get_env("boot_times");
			i_boot_times = atol(c_old_boot_times);
			i_boot_times++;
		  sprintf(c_new_boot_times,"%ld", (long)i_boot_times);
			ef_set_env("boot_times", c_new_boot_times);
			
			// get env -> set cmd init
			c_bootloader = ef_get_env("stop_in_bootloader");
			i_bootloader = atoi(c_bootloader);
			if(i_bootloader == 0)
			{
				Ascii_Restore_Cmd();
				ef_set_env("stop_in_bootloader", "1");
				ef_set_env("xp_se", "000000000");
			}
			ef_save_env();
    } 
//		else
//		{
//			  Log_Str(LOG_LVL_DEBUG, "EasyFlash初始化失败");
//		}
	
		Delay_Ms(100);
		
		Serial_USART_Init();
	  Log_Usart_Init();
	  Log_Str(LOG_LVL_DEBUG, "日志初始化完成");
	  
	  LED_Init();
	  Log_Str(LOG_LVL_DEBUG, "LED初始化完成");
	
	  
		
	  // 72M 7200-1=7199 72M/7200=10KHz=0.1ms
		// 9999+1=10000 0.1*10=1 1* 1000 = 1s
		// start 1ms timer
	  Tim_Init(9, 7199);
	  Log_Str(LOG_LVL_DEBUG, "TIMER初始化完成");
		
		// 1ms timer
		// 0 - 9 10 * 0.1 = 1ms
		// 0 - 4 5 * 0.1 = 0.5ms
		// 0 - 1 2 * 0.1 = 0.2ms
		// 7199 0.1ms
		// 35999 0.02ms
		// 65535 / 7199 = 9
		//         0.01ms
		// 65535 + 1 = 65536
		// 0.02ms
		// 1 000 / 0.02 = 50 000
		// 400ms / 2000 = 0.2ms
		// 200ms / 2000 = 0.1ms
		// 0.01ms = 2 * 0.005
		// 72 / (3600 * 2) = 0.01 * 10 = 0.1
		// 72 / (360 * 2) = 0.01
		// 0.001
		Tim10_Init(1, 3599);
	  Log_Str(LOG_LVL_DEBUG, "TIMER10初始化完成");
		
		Cmd_Filters_Init();
		
		Cmd_Calibration_Init();
		
		Cmd_GetValues_Init();
		
		Ad_Values_Init();
		 
		Log_Str(LOG_LVL_DEBUG, "Cmd初始化完成");
		
		Log_Hex(LOG_LVL_DEBUG, "AC", Cmd_Get_AC());
		 
		AD7195_Init();
	  Log_Str(LOG_LVL_DEBUG, "AD7195初始化完成");
		
//		AD7195_StartBPDSW();
		// 不启动此，电压值不变化
		/* Calibrates channel AIN3(+) - AIN4(-). */
		/* 标定通道3和4 */
    // AD7195_Calibrate(AD7195_MODE_CAL_INT_ZERO, AD7195_CH_AIN3P_AIN4M);
    
    /* Selects unipolar operation and ADC's input range to +-Vref/1. */
//    AD7195_RangeSetup(0, AD7195_CONF_GAIN_128, 1);
//		
//		Log_Hex(LOG_LVL_DEBUG, "Config", AD7195_GetConfig());
//		
//		Log_Hex(LOG_LVL_DEBUG, "Offset", AD7195_GetOffset());
//		
//		Log_Hex(LOG_LVL_DEBUG, "FullScale", AD7195_GetFullScale());
		
		while(1)
		{ 
				//Delay_Ms(20000);
//			  Log_Str(LOG_LVL_DEBUG, "采集数据:");
//			  Log_Ul(LOG_LVL_DEBUG, "Temp:", AD7195_TemperatureRead());
			  AD7195_ChannelSelect(AD7195_CH_AIN3P_AIN4M);
			
//				Log_Hex(LOG_LVL_DEBUG, "Config", AD7195_GetConfig());
//			
//        result = AD7195_SingleConversion();
//			  Log_Ul(LOG_LVL_DEBUG, "weight:", result);
//			  Log_Float(LOG_LVL_DEBUG, "weightf-s:", result * 2.5 / 16777216 / 128 * 1000.0);
//			  Log_Float(LOG_LVL_DEBUG, "weightf:", (result / 8388608.0 - 1) * 2.5 / 128 * 1000.0);
//			
			  
//				result = AD7195_ContinuousReadAvg(6);
//				Log_Ul(LOG_LVL_DEBUG, "weightcv:", result);
//			  // Log_Float(LOG_LVL_DEBUG, "weightf:", result * 2.5 / 16777216 / 128 * 1000.0);
//			  Log_Float(LOG_LVL_DEBUG, "weightcvf:", (result / 8388608.0 - 1) * 2.5 / 128 * 1000.0);
//				Log_Ul(LOG_LVL_DEBUG, "Temp:", AD7195_TemperatureRead());
			// Cmd_Get_AC()
			// Cmd_Get_AC()
			// 50hz - 24
			// 2hz - 600
			// 5hz - 240
			// 10hz - 120
			// 100hz - 12
			// 200hz - 6
			// 400hz  - 4
			// 500hz - 2
			// 1021hz - 1
			AD7195_SetRegisterValue(AD7195_REG_MODE, 
				AD7195_MODE_SEL(AD7195_MODE_CONT) | 
              AD7195_MODE_CLKSRC(AD7195_CLK_INT) |
              AD7195_MODE_RATE(Cmd_Get_AC()),
				3, 1);
			// 读取寄存器状态
			while(1)
			{
					status = AD7195_GetStatus();
					while( !( ((status & AD7195_STAT_RDY) == 0) && ((status & 0x07) == 0x01) ) )
					{
							status = AD7195_GetStatus();
					}
					result =  AD7195_GetRegisterValue(AD7195_REG_DATA, 3, 1);
//					Log_Hex(LOG_LVL_DEBUG, "status:", status);
				 //AD7195_GetRegisterValue(AD7195_REG_DATA, 3, 1);
					//Log_Hex(LOG_LVL_DEBUG, "", result);
					// printf("%d\r\n", result);
//					sprintf(dataBu, "%d\r\n", result);
//					Uart_Send_Data(dataBu, strlen(dataBu));
//					Log_Float(LOG_LVL_DEBUG, "weightf:", (result / 8388608.0 - 1) * 2.5 / 128 * 1000.0);
					//Log_Str(LOG_LVL_DEBUG, "");
					
					Ad_Add_Value(0, AD7195_CH_AIN3P_AIN4M, result);
			}
			
			
			// 写入模式寄存器
//			AD7195_SetRegisterValue(AD7195_REG_MODE, 
//				AD7195_MODE_SEL(AD7195_MODE_SINGLE) | AD7195_MODE_CLKSRC(AD7195_CLK_INT) | AD7195_MODE_RATE(0x020),
//				3, 1);
//			// 读取寄存器状态
//			status = AD7195_GetStatus();
//			while( !( ((status & AD7195_STAT_RDY) == 0) && ((status & 0x07) == 0x01) ) )
//			{
//					status = AD7195_GetStatus();
//			}
//			Log_Hex(LOG_LVL_DEBUG, "status:", status);
//			result = AD7195_GetRegisterValue(AD7195_REG_DATA, 3, 1);
//			Log_Hex(LOG_LVL_DEBUG, "weightch:", result);
//			Log_Float(LOG_LVL_DEBUG, "weightf:", (result / 8388608.0 - 1) * 2.5 / 128 * 1000.0);
			
			// 获取温度传感器值
//			Log_Str(LOG_LVL_DEBUG, "温度传感器:");
//			
//			AD7195_ChannelSelect(AD7195_CH_TEMP_SENSOR);
//			// 写入模式寄存器
//			AD7195_SetRegisterValue(AD7195_REG_MODE, 
//				AD7195_MODE_SEL(AD7195_MODE_SINGLE) | AD7195_MODE_CLKSRC(AD7195_CLK_INT) | AD7195_MODE_RATE(0x020),
//				3, 1);
//			// 读取寄存器状态
//			status = AD7195_GetStatus();
//			while( !( ((status & AD7195_STAT_RDY) == 0) && ((status & 0x07) == 0x02) ) )
//			{
//					status = AD7195_GetStatus();
//			}
//			Log_Hex(LOG_LVL_DEBUG, "status:", status);
//			result = AD7195_GetRegisterValue(AD7195_REG_DATA, 3, 1);
//			Log_Hex(LOG_LVL_DEBUG, "wdh:", result);
//			Log_Float(LOG_LVL_DEBUG, "wdf:", (result - 0x800000) / 2815.0 - 273);
		}
}

//static void test_env(void) {
//    uint32_t i_boot_times = NULL;
//    char *c_old_boot_times, c_new_boot_times[11] = {0};

//    /* get the boot count number from Env */
//    c_old_boot_times = ef_get_env("boot_times");
//    assert_param(c_old_boot_times);
//    i_boot_times = atol(c_old_boot_times);
//    /* boot count +1 */
//    i_boot_times ++;
//    printf("The system now boot %d times\n\r", i_boot_times);
//    /* interger to string */
//    sprintf(c_new_boot_times,"%ld", i_boot_times);
//    /* set and store the boot count number to Env */
//    ef_set_env("boot_times", c_new_boot_times);
//    ef_save_env();
//}
