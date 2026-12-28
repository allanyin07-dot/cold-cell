#include "harness.h"
#include "../logic/ntc.h"

int main(void)
{
    /* temperatures I already know */
    CHECK_NEAR(ntc_to_celsius(2048, 0.0f), 25.0f, 0.1f);
    CHECK_NEAR(ntc_to_celsius(3156, 0.0f),  0.0f, 0.1f);

    /* the calibration offset gets added */
    CHECK_NEAR(ntc_to_celsius(2048, 0.5f), 25.5f, 0.1f);

    /* good readings are accepted */
    CHECK_NEAR(ntc_valid(2048), 1, 0.1f);
    CHECK_NEAR(ntc_valid(3156), 1, 0.1f);

    /* broken sensors are rejected */
    CHECK_NEAR(ntc_valid(0),    0, 0.1f);    /* shorted */
    CHECK_NEAR(ntc_valid(4095), 0, 0.1f);    /* unplugged */

    printf(fails ? "SOME TESTS FAILED\n" : "ALL TESTS PASSED\n");
    return fails;
}
