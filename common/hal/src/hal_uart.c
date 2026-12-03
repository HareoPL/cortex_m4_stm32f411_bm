#include "hal_uart.h"
#include "hal_timebase.h"

#include "stm32f4xx.h"
#include "cmsis_helper.h"

#define USART_BAUDRATE 115200U
#define USART_TIMEOUT_TICKS 100

HAL_Status_T HAL_UART_Init(void)
{
    //Enable clock for GPIOA and USART2
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    //Configure PA2 and PA3 as alternate functions
    // FILL_REG(GPIOA->MODER, GPIO_MODER_MODE2, GPIO_MODER_AF);
    // FILL_REG(GPIOA->MODER, GPIO_MODER_MODE3, GPIO_MODER_AF);
    GPIOA->MODER &= ~(GPIO_MODER_MODE2);                            // CLEAR PA2
    GPIOA->MODER |= (GPIO_MODER_AF << GPIO_MODER_MODE2_Pos);       // set PA3 as Alternate function mode

    GPIOA->MODER &= ~(GPIO_MODER_MODE3);                            // CLEAR PA3
    GPIOA->MODER |= (GPIO_MODER_AF << GPIO_MODER_MODE3_Pos);       // set PA3 as Alternate function mode

    
    //Select alternate function for PA2 and PA3 for USART2
    FILL_REG(GPIOA->AFR[0], GPIO_AFRL_AFSEL2, GPIO_AF_USART);
    FILL_REG(GPIOA->AFR[0], GPIO_AFRL_AFSEL3, GPIO_AF_USART);

    //Set baudrate to 115200
    USART2->BRR = SystemCoreClock / USART_BAUDRATE;

    //Default UART setting (8 data bits, 1 stop bits, no parity)
    USART2->CR2 = 0U;
    USART2->CR3 = 0U;

    //Enable UART with transmitter and receiver
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;

    return HAL_OK;
}

HAL_Status_T HAL_UART_Transmit(uint8_t data)
{
    uint32_t tick = HAL_Timebase_GetTick();
    while (!(USART2->SR & USART_SR_TXE))
    {
        if (HAL_Timebase_GetTick() > tick + USART_TIMEOUT_TICKS)
        {
            return HAL_TIMEOUT;
        }
    }

    USART2->DR = (uint32_t)data;

    tick = HAL_Timebase_GetTick();
    while (!(USART2->SR & USART_SR_TC))
    {
        if (HAL_Timebase_GetTick() > tick + USART_TIMEOUT_TICKS)
        {
            return HAL_TIMEOUT;
        }
    }

    return HAL_OK;
}


HAL_Status_T HAL_UART_TransmitBuff(uint8_t* data, uint32_t max_len)
{
    uint32_t cnt = 0;

    while (*data != 0 && (max_len == 0 || (cnt<max_len)))
    {
        HAL_Status_T res = HAL_UART_Transmit(*data);
        if (res != HAL_OK)
        {
            return res;
        }
        data++;
        cnt++;
    }

    return HAL_OK;
}

int __io_putchar(int ch)
{
    HAL_UART_Transmit((uint8_t)ch);
    return ch;
}