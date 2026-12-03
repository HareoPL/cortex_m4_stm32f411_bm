#include "hal_timebase.h"
#include "stm32f4xx.h"

static volatile uint32_t _s_tick = 0;

HAL_Status_T HAL_Timebase_Init(void)
{
    SysTick_Config(SystemCoreClock / 1000);
    _s_tick = 0;
}

HAL_Status_T HAL_Timebase_Delay_ms(uint32_t delay_ms)
{
    uint32_t start = _s_tick;

    while ((_s_tick - start) < delay_ms)
    {

    }

    return HAL_OK;
}

uint32_t HAL_Timebase_GetTick(void)
{
    return _s_tick;
}

void SysTick_Handler(void)
{
    _s_tick++;
}