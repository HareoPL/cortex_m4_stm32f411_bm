#include <stdint.h>
#include <stdio.h>

#include "hal_led.h"
#include "hal_timebase.h"
#include "hal_uart.h"

void main(void)
{
    HAL_LED_Init();
    HAL_Timebase_Init();
    HAL_UART_Init();

    while(1)
    {
        HAL_LED_Toggle();
        //HAL_UART_TransmitBuff("Hello\n", 0);
        printf("Hello\n");
        HAL_Timebase_Delay_ms(1000);
    }
}