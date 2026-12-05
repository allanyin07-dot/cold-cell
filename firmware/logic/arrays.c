#include <stdio.h>

int main(void) {
    float temps [3] = {21.0f, 0.0f, -18.0f};
    for (int i = 0; i < 3; i++) {
        printf("%.1f\n", temps[i]);
    }
    printf("%zu\n", sizeof (temps) / sizeof (temps[0]));
    printf("Size of temps: %zu bytes\n", sizeof(temps));
    
    return 0;
}