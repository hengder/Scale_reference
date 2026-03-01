#include "easyflash.h"
#include "stdint.h"
#include <map>
#include <iostream>
using namespace std;

map<const char*, const char*> values;

size_t ef_get_env_blob(const char* key, void* value_buf, size_t buf_len, size_t* saved_value_len)
{
	return 1;
}

bool ef_get_env_obj(const char* key, env_node_obj_t env)
{
	return 1;
}

size_t ef_read_env_value(env_node_obj_t env, uint8_t* value_buf, size_t buf_len) 
{
	return EF_NO_ERR;
}
EfErrCode ef_set_env_blob(const char* key, const void* value_buf, size_t buf_len)
{
	return EF_NO_ERR;
}

/* ef_env.c, ef_env_legacy_wl.c and ef_env_legacy.c */
EfErrCode ef_load_env(void)
{
	return EF_NO_ERR;
}
void ef_print_env(void) 
{
	
}
char* ef_get_env(const char* key)
{
	return _strdup(values[key]);
}
EfErrCode ef_set_env(const char* key, const char* value)
{
	values[key] = value;
	return EF_NO_ERR;
}
EfErrCode ef_del_env(const char* key)
{
	values.erase(key);
	return EF_NO_ERR;
}
EfErrCode ef_save_env(void) 
{
	return EF_NO_ERR;
}
EfErrCode ef_env_set_default(void)
{
	return EF_NO_ERR;
}
size_t ef_get_env_write_bytes(void)
{
	return 1;
}
EfErrCode ef_set_and_save_env(const char* key, const char* value)
{
	return EF_NO_ERR;
}
EfErrCode ef_del_and_save_env(const char* key)
{
	return EF_NO_ERR;
}
