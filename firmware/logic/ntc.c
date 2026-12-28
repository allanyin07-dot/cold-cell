#include "ntc.h"
#include <math.h>

#define COUNTS_MIN  500      /* below this: shorted */
#define COUNTS_MAX  3900     /* above this: unplugged */
#define R_FIXED 10000.0f
#define R0 10000.0f
#define BETA 3950.0f
#define T0_K 298.15f


int ntc_valid(uint16_t counts)
{
    return (counts >= COUNTS_MIN) && (counts <= COUNTS_MAX);
}

float ntc_to_celsius(uint16_t counts, float offset_c)
{
    float r = R_FIXED * (float)counts / (4095.0f - (float)counts);
    float inv_t = (1.0f / T0_K) + (1.0f / BETA) * logf(r / R0);
    return (1.0f / inv_t) - 273.15f + offset_c;
}