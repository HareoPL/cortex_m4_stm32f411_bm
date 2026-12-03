#ifndef _HAL_UART_H
#define _HAL_UART_H

#include <stdint.h>

#include "hal_common.h"


HAL_Status_T HAL_UART_Init(void);
HAL_Status_T HAL_UART_Transmit(uint8_t data);
HAL_Status_T HAL_UART_TransmitBuff(uint8_t* data, uint32_t max_len);

#endif