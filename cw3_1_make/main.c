#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#include "stm32f4xx.h"


void main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;                // ENABLE AHB1

    GPIOA->MODER &= ~(3U << GPIO_MODER_MODE5_Pos);      // clear    
    GPIOA->MODER |= 1U << GPIO_MODER_MODE5_Pos;         // set General purpose output mode

    GPIOA->OTYPER &= ~(1U << GPIO_OTYPER_OT5_Pos);      // 0: Output push-pull (reset state)
    
    while(1)
    {
        GPIOA->ODR ^= GPIO_ODR_OD5_Msk;

        for (volatile int i = 0; i < 900000; i++)
        {
            /* code */
        }
        
    }
}