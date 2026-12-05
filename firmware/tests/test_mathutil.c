#include "harness.h"
#include "../logic/mathutil.h"

int main(void) {
    CHECK_NEAR(c_to_k(0.0f), 273.15f, 0.01f);
    CHECK_NEAR(c_to_k(-18.0f), 255.15f, 0.01f);
    printf(fails ? "SOME TESTS FAILED\n" : "ALL TESTS PASSED\n");
    return fails;
}