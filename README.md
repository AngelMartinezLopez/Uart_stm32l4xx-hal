# STM32 UART Communication Module

A lightweight STM32 HAL-based module for UART communication without using STM32CubeMX.

The module configures the UART peripheral in software and provides a simple interface for blocking data transmission.

It encapsulates the UART hardware configuration and HAL handle, exposing a minimal public API to the application.

The module is independent of any application scheduler or RTOS.

> **Current implementation:** LPUART1, PCLK1 clock source, 115200 baud rate, 8 data bits, no parity, 1 stop bit and no hardware flow control. Check the peripheral availability, pin mapping and clock configuration before using it on another STM32 device.

## Features

- Configures LPUART1 directly through STM32 HAL.
- Configures the UART peripheral clock source to PCLK1.
- Configures PA2 as TX and PA3 as RX using alternate function AF8.
- Provides `UART_Init()` and `UART_Transmit()` public functions.
- Uses blocking transmission through `HAL_UART_Transmit()`.
- Supports configurable transmission timeouts.
- Validates transmission buffer pointers and data length.
- Keeps the HAL UART handle private to the module.
- Does not require CubeMX-generated UART configuration.
- Does not depend on a scheduler or RTOS.

## Repository contents

Add the module source and header files to your STM32 project:

```text
uart/
├── uart.c
└── uart.h
```

The exact folder structure is not important, provided that `uart.c` is compiled and the directory containing `uart.h` is included in the compiler include paths.

## Configuration

The current configuration is defined in `uart.h`:

```c
#define UART_BAUDRATE          115200U
#define UART_TIMEOUT_MS        5U
```

| Parameter | Meaning | Current value |
|---|---|---:|
| `UART_BAUDRATE` | UART communication baud rate | 115200 |
| `UART_TIMEOUT_MS` | Default timeout value for application transmissions | 5 ms |

The UART peripheral is configured with the following parameters:

| Parameter | Configuration |
|---|---|
| Peripheral | LPUART1 |
| Clock source | PCLK1 |
| Baud rate | 115200 |
| Word length | 8 bits |
| Stop bits | 1 |
| Parity | None |
| TX/RX mode | Transmit and receive |
| Hardware flow control | None |
| Oversampling | 16 |
| One-bit sampling | Disabled |
| Advanced features | None |

The default timeout macro is provided for application use. The actual timeout is passed explicitly to `UART_Transmit()`.

## Integration into an STM32 project

### 1. Enable the HAL UART module

Open the project's `stm32l4xx_hal_conf.h` file and make sure the UART HAL module is enabled:

```c
#define HAL_UART_MODULE_ENABLED
```

This enables the general UART HAL driver.

### 2. Include the HAL UART source in the build

Make sure the project compiles the appropriate HAL UART source file:

```text
stm32l4xx_hal_uart.c
```

The corresponding HAL driver header and source must be available in the project.

Also ensure that the required HAL core, RCC and GPIO sources are included in the build.

### 3. Add the module files

Add `uart.c` to the project build and make `uart.h` available through the compiler include path.

The module handles the UART peripheral configuration internally. The application does not need to configure LPUART1 separately.

### 4. Check the GPIO configuration

The current implementation uses the following GPIO mapping:

| Signal | GPIO pin | Alternate function |
|---|---|---|
| LPUART1_TX | PA2 | AF8 |
| LPUART1_RX | PA3 | AF8 |

GPIO configuration:

- Mode: Alternate Function Push-Pull.
- Pull-up/Pull-down: No pull.
- GPIO speed: Very High.
- Alternate function: AF8.

Make sure these pins are available and not assigned to another peripheral.

### 5. Check the peripheral clock configuration

LPUART1 uses PCLK1 as its clock source.

The system clock and APB1 peripheral clock configuration must be initialized before calling `UART_Init()`.

The selected peripheral clock must support the requested baud rate with acceptable accuracy.

## Public API

Include the module header:

```c
#include "uart.h"
```

### `UART_Init()`

Initializes the LPUART1 peripheral.

The function configures:

- LPUART1 peripheral clock.
- GPIOA TX/RX alternate functions.
- UART communication parameters.
- Internal HAL UART handle.

Call once during application initialization, after system clock configuration.

Returns `HAL_OK` on success or `HAL_ERROR` if initialization fails.

### `UART_Transmit()`

Transmits data through the configured UART peripheral using blocking mode.

Function prototype:

```c
HAL_StatusTypeDef UART_Transmit(const uint8_t *data,
                                uint16_t size,
                                uint32_t timeout);
```

Parameters:

| Parameter | Description |
|---|---|
| `data` | Pointer to the data buffer to transmit. |
| `size` | Number of bytes to transmit. |
| `timeout` | Maximum transmission waiting time in milliseconds. |

The function validates the input parameters before calling the HAL transmission function.

It rejects:

- NULL data pointers.
- Zero-length transmissions.

The function blocks execution until transmission completes or the specified timeout expires.

Returns the corresponding HAL status:

- `HAL_OK`: Transmission completed successfully.
- `HAL_ERROR`: Transmission error.
- `HAL_BUSY`: UART peripheral is busy.
- `HAL_TIMEOUT`: Transmission timeout.

## Example: `main.c`

The following example initializes the HAL, configures the system clock, initializes the UART module and transmits a message.

```c
#include "main.h"
#include "uart.h"
#include <string.h>

/* Application-specific functions */
static void SystemClock_Config(void);

int main(void)
{
    HAL_Init();

    /*
     * Configure the system clock before initializing UART.
     * LPUART1 uses PCLK1 as its clock source.
     */
    SystemClock_Config();

    /*
     * Initialize LPUART1 and its GPIO configuration.
     */
    if (UART_Init() != HAL_OK)
    {
        Error_Handler();
    }

    /*
     * Example message transmission.
     */
    static const uint8_t message[] = "UART module initialized\r\n";

    if (UART_Transmit(message,
                      sizeof(message) - 1U,
                      UART_TIMEOUT_MS) != HAL_OK)
    {
        Error_Handler();
    }

    while (1)
    {
        /*
         * Application main loop.
         *
         * UART transmissions can be requested whenever necessary.
         */
    }
}

static void SystemClock_Config(void)
{
    /*
     * Use the clock configuration for your target STM32.
     * This function is normally provided by the application.
     */
}
```

`Error_Handler()` is commonly provided by the STM32 application template. If it is not present in your project, provide an application-specific error handler.

## Execution model

The module uses blocking transmission through the STM32 HAL driver.

```text
             Application request
                      |
                      v
              UART_Transmit()
                      |
                      v
              Validate parameters
                      |
                      v
             HAL_UART_Transmit()
                      |
                      v
              Blocking transmission
                      |
              +-------+-------+
              |               |
              v               v
          Completed        Timeout/Error
              |               |
              v               v
          HAL_OK         HAL status
              |               |
              +-------+-------+
                      |
                      v
               Return to caller
```

The transmission is performed in the context of the calling application.

While the function is executing, the calling code remains blocked until the transmission completes or the timeout expires.

No application processing is performed inside a UART interrupt callback by this module.

## Important considerations

- **Peripheral ownership:** This implementation reserves LPUART1. Do not configure or use the same peripheral from another application module.
- **GPIO ownership:** PA2 and PA3 are assigned to LPUART1. Make sure they are not used by other peripherals.
- **Clock configuration:** The LPUART1 clock source must be configured before calling `UART_Init()`. Changes to the peripheral clock after initialization may invalidate the configured baud rate.
- **Blocking operation:** `UART_Transmit()` blocks the calling execution context until the transmission completes or the timeout expires.
- **Timeout selection:** The timeout must account for the amount of data being transmitted and the configured baud rate. A 5 ms timeout may be insufficient for larger buffers.
- **Transmission concurrency:** Avoid simultaneous transmission requests from different application contexts. The module does not provide an independent transmission queue or mutex.
- **Buffer validity:** The data buffer must remain valid throughout the blocking transmission.
- **HAL driver availability:** Make sure `stm32l4xx_hal_uart.c` is included in the project build.
- **Hardware compatibility:** Verify the LPUART1 availability, GPIO alternate functions and clock configuration against the reference manual for the target STM32 device.

## License

Choose and add a license before redistributing this repository. If the repository is intended for personal use, a public repository without a license does not automatically grant others permission to reuse, modify or redistribute its contents.