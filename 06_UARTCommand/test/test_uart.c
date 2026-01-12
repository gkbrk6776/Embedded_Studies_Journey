#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "uart_controller.h"
#include "hal_uart.h"
#include "hal_gpio.h"

static uint8_t mock_rx_byte = 0;
static bool has_rx_data = false;
static char mock_tx_buffer[128];
static int tx_idx = 0;
static GPIO_PinState mock_led = GPIO_PIN_RESET;

/* --- MOCKS --- */
HAL_Status HAL_UART_Transmit(const uint8_t *pData, uint16_t size, uint32_t timeout) {
    for(int i=0; i<size && tx_idx < 127; i++) {
        mock_tx_buffer[tx_idx++] = pData[i];
    }
    mock_tx_buffer[tx_idx] = '\0';
    return HAL_OK;
}

HAL_Status HAL_UART_Receive(uint8_t *pData, uint16_t size, uint32_t timeout) {
    if (has_rx_data) {
        *pData = mock_rx_byte;
        has_rx_data = false;
        return HAL_OK;
    }
    return HAL_TIMEOUT;
}

void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state) {
    if(device == LED_GREEN) mock_led = state;
}

void test_uart_command_led_on(void) {
    tx_idx = 0;
    mock_led = GPIO_PIN_RESET;
    
    // Simulate typing "LED_ON\n"
    const char *cmd = "LED_ON\n";
    for(int i=0; cmd[i] != '\0'; i++) {
        mock_rx_byte = cmd[i];
        has_rx_data = true;
        UartController_Update();
    }
    
    /* 
     * --- LOGIC CHECK ---
     * After completing the code, the LED should be SET.
     */
    // assert(mock_led == GPIO_PIN_SET);
    // assert(strstr(mock_tx_buffer, "OK") != NULL);
    
    printf("test_uart_command_led_on finished.\n");
}

int main() {
    printf("Running UART Controller Tests...\n");
    test_uart_command_led_on();
    printf("Tests completed!\n");
    return 0;
}
