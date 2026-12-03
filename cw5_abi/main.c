#include <stdint.h>
#include <stdio.h>

// __attribute__((always_inline)) static inline 
int add(int a, int b)
{
    int c = a + b;

    return c;
}

void main(void)
{

    int a = 0xDEAD;
    int b = 0xBEEF;

    volatile int sum = add(a, b);
    
    a++;
    b++;
    sum = add(a, b);

    while(1)
    {
    }
}