#ifndef   _ASCII_PRO_H
#define   _ASCII_PRO_H

#ifdef __cplusplus
 extern "C" {
#endif 

#include "stdint.h"

// https://blog.csdn.net/wanxuncpx/article/details/78009490?utm_medium=distribute.pc_relevant.none-task-blog-baidujs_title-1&spm=1001.2101.3001.4242
// https://blog.csdn.net/qq_26918203/article/details/107562161?utm_medium=distribute.pc_relevant.none-task-blog-2%7Edefault%7EBlogCommendFromBaidu%7Edefault-7.control&depth_1-utm_source=distribute.pc_relevant.none-task-blog-2%7Edefault%7EBlogCommendFromBaidu%7Edefault-7.control

#define CMD_MAX_PARM_COUNT 10


typedef struct
{
	char* addr;
	char* name;
	char* param[CMD_MAX_PARM_COUNT];
	uint8_t paramCount;
}Cmd_Contentdpe_t;

typedef uint8_t (*pFunHook) (Cmd_Contentdpe_t cmdContent);
/*
 * 命令恢复出厂设置
 */
typedef uint8_t (*pFunRestore)();

typedef struct
{
	  const char * const pcCmdGroup; // 指令组
	  const char * const pcCmdStr; // 指令字符串
	  const char * const pcHelpStr; // 命令描述，必须以\r\n结束
	  const pFunHook pxCmdHook; // 指向回调函数的指针,处理成功返回1，失败返回0
	  const pFunRestore pxCmdRestore; // 恢复出厂设置
}Cmd_Typedpe_t;	


uint8_t Ascii_Handler_Cmd(void *pcBuff, uint16_t len);

/*
 * 各个命令恢复出厂设置
 * return
 * 1：恢复出厂设置成功
 * 0：恢复出厂设置失败
 */
uint8_t Ascii_Restore_Cmd(void);

#ifdef __cplusplus
}
#endif

#endif
