/*
 * uart.c
 *
 *  Created on: 15 dic 2026
 *      Author: amart
 */

#include "uart.h"

/* Private UART handle */
static UART_HandleTypeDef huart;

static void UART_GPIO_LPUART1_Init(void);
static HAL_StatusTypeDef UART_Clock_Init(void);

/**
 * @brief Initialize LPUART1.
 *
 * PA2: LPUART1_TX
 * PA3: LPUART1_RX
 * Baudrate: 115200
 */
HAL_StatusTypeDef UART_Init(void)
{
	HAL_StatusTypeDef status;

	status = UART_Clock_Init();

	if (status != HAL_OK) {
		return status;
	}

    /* Configure LPUART1 */
    huart.Instance = LPUART1;
    huart.Init.BaudRate = UART_BAUDRATE;
    huart.Init.WordLength = UART_WORDLENGTH_8B;
    huart.Init.StopBits = UART_STOPBITS_1;
    huart.Init.Parity = UART_PARITY_NONE;
    huart.Init.Mode = UART_MODE_TX_RX;
    huart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart.Init.OverSampling = UART_OVERSAMPLING_16;
    huart.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;

    return HAL_UART_Init(&huart);
}

void HAL_UART_MspInit(UART_HandleTypeDef *huart) {

	if (huart->Instance == LPUART1) {
		UART_GPIO_LPUART1_Init();
	}
}


/**
 * @brief Transmit data through LPUART1.
 */
HAL_StatusTypeDef UART_Transmit(const uint8_t *data,
                                uint16_t size,
                                uint32_t timeout)
{
    if ((data == NULL) || (size == 0U))
    {
        return HAL_ERROR;
    }

    return HAL_UART_Transmit(&huart,
                             (uint8_t *)data,
                             size,
                             timeout);
}

static HAL_StatusTypeDef UART_Clock_Init(void) {

	RCC_PeriphCLKInitTypeDef PeriphClkInit = { 0 };

	/* Configure LPUART1 clock source */
	PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_LPUART1;
	PeriphClkInit.Lpuart1ClockSelection = RCC_LPUART1CLKSOURCE_PCLK1;

	HAL_StatusTypeDef status = HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit);

	if (status != HAL_OK) {
		return status;
	}

	__HAL_RCC_LPUART1_CLK_ENABLE();

	return HAL_OK;
}

static void UART_GPIO_LPUART1_Init(void) {

	/* Enable GPIOA clock */
	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitTypeDef GPIO_InitStruct = { 0 };

	/* Configure PA2 and PA3 */
	GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_LPUART1;

	HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}
