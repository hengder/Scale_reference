#include "pro_env.h"
#include "ef_types.h"

bool pe_get_bool(const char* key) 
{
    return ef_get_bool(key);
}

char pe_get_char(const char* key) {
    return ef_get_char(key);
}

short pe_get_short(const char* key) {
    return ef_get_short(key);
}

int pe_get_int(const char* key) {
    return ef_get_int(key);
}

long pe_get_long(const char* key) {
    return ef_get_long(key);
}

float pe_get_float(const char* key) {
    return ef_get_float(key);
}

double pe_get_double(const char* key) {
    return ef_get_double(key);
}

void pe_get_bool_array(const char* key, bool* value) {
    ef_get_bool_array(key, value);
}

void pe_get_char_array(const char* key, char* value) {
    ef_get_char_array(key, value);
}

void pe_get_short_array(const char* key, short* value) {
    ef_get_short_array(key, value);
}

void pe_get_int_array(const char* key, int* value) {
    ef_get_int_array(key, value);
}

void pe_get_long_array(const char* key, long* value) {
    ef_get_long_array(key, value);
}

void pe_get_float_array(const char* key, float* value) {
    ef_get_float_array(key, value);
}

void pe_get_double_array(const char* key, double* value) {
    ef_get_double_array(key, value);
}

void pe_get_string_array(const char* key, char** value) {
    ef_get_string_array(key, value);
}

EfErrCode pe_set_bool(const char* key, bool value) 
{
    return ef_set_bool(key, value);
}

EfErrCode pe_set_char(const char* key, char value) {
    return ef_set_char(key, value);
}

EfErrCode pe_set_short(const char* key, short value) {
    return ef_set_short(key, value);
}

EfErrCode pe_set_int(const char* key, int value) {
    return ef_set_int(key, value);
}

EfErrCode pe_set_long(const char* key, long value) {
    return ef_set_long(key, value);
}

EfErrCode pe_set_float(const char* key, float value) {
    return ef_set_float(key, value);
}

EfErrCode pe_set_double(const char* key, double value) {
    return ef_set_double(key, value);
}

EfErrCode pe_set_bool_array(const char* key, bool* value, size_t len) {
    return ef_set_bool_array(key, value, len);
}

EfErrCode pe_set_char_array(const char* key, char* value, size_t len) {
    return ef_set_char_array(key, value, len);
}

EfErrCode pe_set_short_array(const char* key, short* value, size_t len) {
    return ef_set_short_array(key, value, len);
}

EfErrCode pe_set_int_array(const char* key, int* value, size_t len) {
    return ef_set_int_array(key, value, len);
}

EfErrCode pe_set_long_array(const char* key, long* value, size_t len) {
    return ef_set_long_array(key, value, len);
}

EfErrCode pe_set_float_array(const char* key, float* value, size_t len) {
    return ef_set_float_array(key, value, len);
}

EfErrCode pe_set_double_array(const char* key, double* value, size_t len) {
    return ef_set_double_array(key, value, len);
}

EfErrCode pe_set_string_array(const char* key, char** value, size_t len) {
    return ef_set_string_array(key, value, len);
}
