#ifndef NTC_H
#define NTC_H

#include <stdint.h>

int ntc_valid(uint16_t counts);
float ntc_to_celsius(uint16_t counts, float offset_c);

#endif