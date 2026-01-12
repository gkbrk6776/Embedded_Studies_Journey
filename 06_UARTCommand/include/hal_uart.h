#ifndef HAL_UART_H
#define HAL_UART_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    HAL_OK = 0,
    HAL_ERROR = 1,
    HAL_BUSY = 2,
    HAL_TIMEOUT = 3
} HAL_Status;

/* 
 * HAL_UART_Transmit: Sends data over UART.
 * This is usually a blocking function in simple HALs.
 */
HAL_Status HAL_UART_Transmit(const uint8_t *pData, uint16_t size, uint32_t timeout);

/* 
 * HAL_UART_Receive: Receives data over UART.
 * Returns HAL_OK if data was received, HAL_TIMEOUT if not.
 */
HAL_Status HAL_UART_Receive(uint8_t *pData, uint16_t size, uint32_t timeout);

#endif // HAL_UART_H
