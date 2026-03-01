#ifndef   _X_UTIL_H
#define   _X_UTIL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"

/*
 * 判断字符串中的所有字符是某一个字符
 * return
 * 1 : 所有字符都是字符zf
 * 0 : 不是所有字符都是zf
 */
uint8_t IsAllChar(char* content, char zf);

char *x_itoa(int num, char *str, int radix);

char *x_ltoa(long num, char *str, int radix);

char* Str2Upper(char* str);

#ifdef __cplusplus
}
#endif

#endif
