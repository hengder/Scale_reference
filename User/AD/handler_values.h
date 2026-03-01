#ifndef _Handler_VALUES_H
#define _Handler_VALUES_H

#ifdef __cplusplus
extern "C" {
#endif 

#include <stdint.h>

double Handler_ZeroFull(double zeroValue, double zeroMeValue, double fullValue, double fullMeValue, double value);

double Handler_NLine(long* mvValues, long* meValues, uint8_t arrCount, double value);


#ifdef __cplusplus
}
#endif

#endif
