#include <stdint.h>

char data[4];
char txt[16] = "Hello";

extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

void main(void);

void _start()
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata)
    {
        *dst = *src;
        dst++;
        src++;
    }

    dst = &_sbss;
    while (dst < &_ebss)
    {
        *dst = 0;
        dst++;
    }

    main();
    while(1){};
}

void main(void)
{
    int x = 0;

    while(1)
    {
        x++;
        data[0] = x;
    }
}