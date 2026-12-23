/*
 * uart.h
 *
 *  Created on: 15 dic 2026
 *      Author: amart
 */


#ifndef UART_H
#define UART_H

#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_uart.h"

/* UART configuration */
#define UART_BAUDRATE          115200U
#define UART_TIMEOUT_MS        5U

/* Public functions */
HAL_StatusTypeDef UART_Init(void);

HAL_StatusTypeDef UART_Transmit(const uint8_t *data,
                                uint16_t size,
                                uint32_t timeout);

#endif /* UART_H */
