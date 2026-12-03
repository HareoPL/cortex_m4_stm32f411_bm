#ifndef _HAL_TIMEBASE_H
#define _HAL_TIMEBASE_H

#include <stdint.h>

#include "hal_common.h"

HAL_Status_T HAL_Timebase_Init(void);
HAL_Status_T HAL_Timebase_Delay_ms(uint32_t delay_ms);
uint32_t HAL_Timebase_GetTick(void);

#endif