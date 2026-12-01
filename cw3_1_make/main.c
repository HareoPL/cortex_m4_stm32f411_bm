#include <stdint.h>
#include <string.h>
#include <stdlib.h>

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

#define _IO                     *(volatile uint32_t*)

#define BASE_ADDRESS            0x40000000
#define RCC_BASE                (BASE_ADDRESS + 0x23800)
#define RCC_AHB1ENR             _IO(RCC_BASE + 0x30)
#define RCC_AHB1ENR_GPIOA_EN    (1U << 0)


#define GPIOA_BASE              (BASE_ADDRESS + 0x20000)
#define GPIOA_MODER             _IO(GPIOA_BASE + 0x00)

#define GPIO_MODER_PIN5_POS     (10)     
#define GPIOA_ODR               _IO(GPIOA_BASE + 0x14)
#define GPIOA_ODR_PIN5          (1U << 5)

#define GPIO_BSRR              _IO( GPIOA_BASE +  0x18)

#define LD1_SET                 (1U << 5)
#define LD1_RESET               (1U << 21)

void main(void)
{

    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOA_EN;            // enable clock for GPIOA
    GPIOA_MODER |= (1U << GPIO_MODER_PIN5_POS);     // set gpio A pin 5 as output mode

    GPIO_BSRR = LD1_SET;                            // For atomic set pin

    for (volatile int i = 0; i < 900000; i++)
    {
        /* code */
    }
    GPIO_BSRR = LD1_RESET;                          // For atomic reset pin
    
    while(1)
    {
        GPIOA_ODR ^= GPIOA_ODR_PIN5;
        for (volatile int i = 0; i < 900000; i++)
        {
            /* code */
        }
        
    }
}