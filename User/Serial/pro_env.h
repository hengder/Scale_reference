#ifndef   _PRO_ENV_H
#define   _PRO_ENV_H

#ifdef __cplusplus
extern "C" {
#endif 

#include "stdint.h"
#include "easyflash.h"
#include "ef_types.h"

bool pe_get_bool(const char* key);
char pe_get_char(const char* key);
short pe_get_short(const char* key);
int pe_get_int(const char* key);
long pe_get_long(const char* key);
float pe_get_float(const char* key);
double pe_get_double(const char* key);
void pe_get_bool_array(const char* key, bool* value);
void pe_get_char_array(const char* key, char* value);
void pe_get_short_array(const char* key, short* value);
void pe_get_int_array(const char* key, int* value);
void pe_get_long_array(const char* key, long* value);
void pe_get_float_array(const char* key, float* value);
void pe_get_double_array(const char* key, double* value);
void pe_get_string_array(const char* key, char** value);
EfErrCode pe_set_bool(const char* key, bool value);
EfErrCode pe_set_char(const char* key, char value);
EfErrCode pe_set_short(const char* key, short value);
EfErrCode pe_set_int(const char* key, int value);
EfErrCode pe_set_long(const char* key, long value);
EfErrCode pe_set_float(const char* key, float value);
EfErrCode pe_set_double(const char* key, double value);
EfErrCode pe_set_bool_array(const char* key, bool* value, size_t len);
EfErrCode pe_set_char_array(const char* key, char* value, size_t len);
EfErrCode pe_set_short_array(const char* key, short* value, size_t len);
EfErrCode pe_set_int_array(const char* key, int* value, size_t len);
EfErrCode pe_set_long_array(const char* key, long* value, size_t len);
EfErrCode pe_set_float_array(const char* key, float* value, size_t len);
EfErrCode pe_set_double_array(const char* key, double* value, size_t len);
EfErrCode pe_set_string_array(const char* key, char** value, size_t len);

#ifdef __cplusplus
}
#endif

#endif
