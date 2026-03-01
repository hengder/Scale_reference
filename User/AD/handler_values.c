#include "handler_values.h"


uint8_t hvArrIndex = 0;
uint8_t calIndex = 0;

double Handler_ZeroFull(double zeroValue, double zeroMeValue,
	double fullValue, double fullMeValue,
	double value)
{
	// 500, 500, 10000, 9987, 503
	// (500 - 9987) / (500 - 10000) = 0.998631
	// 503 - 500 = 3
	// 497.004
	return (double)fullMeValue + (fullMeValue - zeroMeValue) / (fullValue - zeroValue) * (value - fullValue);
}

double Handler_NLine(long* mvValues, long* meValues, uint8_t arrCount, double value)
{
	for (hvArrIndex = 0; hvArrIndex < arrCount; hvArrIndex++)
	{
		if (value < mvValues[hvArrIndex])
		{
			calIndex = hvArrIndex;
			break;
		}
	}
	if (calIndex == 0)
	{
		if (value < mvValues[0])
		{
			calIndex = 1;
		}
		else
		{
			calIndex = arrCount - 1;
		}
	}
	return Handler_ZeroFull(mvValues[calIndex - 1], meValues[calIndex - 1], mvValues[calIndex], meValues[calIndex], value);
}

