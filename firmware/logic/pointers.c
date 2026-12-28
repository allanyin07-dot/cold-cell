#include <stdio.h>
 
void broken(int x)
{
    x = 2*x;
}

void double_it(int *x)
{
    *x = *x * 2;
}

int main(void)
{
    int n = 5;

    broken(n);
    printf("n is %d\n", n);

    double_it(&n);
    printf("after double_it: %d\n", n);

    printf("address of n: %p\n", (void *)&n);

    return 0;
}