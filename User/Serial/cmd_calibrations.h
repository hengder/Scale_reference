#ifndef   _CMD_CALIBRATIONS_H
#define   _CMD_CALIBRATIONS_H

#ifdef __cplusplus
 extern "C" {
#endif
	 
#include <stdint.h>
#include "ascii_pro.h"

void Cmd_Calibration_Init(void);

/*
 * set calibration type
 */
uint8_t Cmd_CT(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CT_Restore(void);

uint8_t Cmd_Get_CT(void);
	 
/*
 * set calibration zero value
 */
uint8_t Cmd_CZ(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CZ_Restore(void);

long Cmd_Get_CZ(void);

/*
 * set calibration full value
 */
uint8_t Cmd_CF(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CF_Restore(void);

long Cmd_Get_CF_MV(void);

long Cmd_Get_CF_ME(void);

/*
 * set linear calibration point
 */
uint8_t Cmd_CN(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CN_Restore(void);

long* Cmd_Get_CN_MV(void);

long* Cmd_Get_CN_ME(void);

/*
 * set linear calibration number
 */
uint8_t Cmd_CU(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CU_Restore(void);

uint8_t Cmd_Get_CU(void);

/*
 * save calibration
 */
uint8_t Cmd_CS(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CS_Restore(void);

/*
 * set float point pos
 */
uint8_t Cmd_CP(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CP_Restore(void);

uint8_t Cmd_Get_CP(void);

/*
 * get calibration num
 */
uint8_t Cmd_CE(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CE_Restore(void);

/*
 * set mul application
 */
uint8_t Cmd_CM(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CM_Restore(void);

long* Cmd_Get_CM(void);

/*
 * start mul range/interval application
 */
uint8_t Cmd_CR(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CR_Restore(void);

uint8_t Cmd_Get_CR(void);

/*
 * set min output value
 */
uint8_t Cmd_CI(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CI_Restore(void);

long Cmd_Get_CI(void);

/*
 * set display step
 */
uint8_t Cmd_CD(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CD_Restore(void);

char* Cmd_Get_CD(void);

/*
 * set zero track
 */
uint8_t Cmd_CO(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CO_Restore(void);

/*
 * set zero range
 */
uint8_t Cmd_CK(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CK_Restore(void);

/*
 * init zero range
 */
uint8_t Cmd_CA(Cmd_Contentdpe_t cmdContent);

uint8_t Cmd_CA_Restore(void);

#ifdef __cplusplus
}
#endif

#endif
