#include <stdio.h>
#include <math.h>

static int fails = 0;

#define CHECK_NEAR(actual, expected, tol) do { \
    if (fabsf((actual) - (expected)) > (tol)) { \
        printf("FAIL line %d: got %f, wanted %f\n", __LINE__, \
            (double)(actual), (double)(expected)); \
        fails++; } } while (0)