#include <stdint.h>
#include <string.h>
#include <stdlib.h>

char data[4];
char txt[16] = "Hello";

extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern void __libc_init_array(void);
void main(void);

void _init_start()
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

    __libc_init_array();
    main();
    while(1){};
}

void main(void)
{
    int x = 0;
    char* txt_cpy;

    strcpy(txt, "World");

    // txt_cpy = (char*)malloc(16);
    // strcpy(txt_cpy, txt); 

    while(1)
    {
        x++;
        data[0] = x;
    }
}