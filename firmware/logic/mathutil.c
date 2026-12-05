#include "mathutil.h"


static float offset_k(void) {      // private helper: only this file can see it
    return 273.15f;
}

float c_to_k(float c) {            // public: main.c can call this
    return c + offset_k();
}