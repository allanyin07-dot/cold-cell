#include <stdio.h> 
#include <stdint.h> 


typedef struct {
    float   temp_c;
    float   volts;
    int16_t current_ma;   /* signed: charging current is negative */
} Reading;

typedef enum { STATE_IDLE, STATE_HEATING, STATE_CHARGING, STATE_FAULT } SystemState;

int main (void){
    Reading r = {.temp_c = -10.0f, .volts = 3.70f, .current_ma = -500};
    printf("Temperature is: %.1f, Volts is: %.2f, Current in (mA): %d\n",r.temp_c, r.volts, r.current_ma);
    SystemState s = STATE_HEATING;
    switch (s) {
    case STATE_IDLE:
        printf("IDLE\n");
        break;
    case STATE_HEATING:
        printf("HEATING\n");
        break;
    case STATE_CHARGING:
        printf("CHARGING\n");
        break;
    case STATE_FAULT:
        printf("FAULT\n");
        break;
    default:
        printf("UNKNOWN\n");
        break;
}
    return 0;
}