#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <string.h>
#include "hal_uart.h"
#include "hal_gpio.h"
#include "uart_controller.h"

static GPIO_PinState sim_led = GPIO_PIN_RESET;

/* --- SIMULATED HAL --- */

HAL_Status HAL_UART_Transmit(const uint8_t *pData, uint16_t size, uint32_t timeout) {
    (void)timeout;
    for(uint16_t i=0; i<size; i++) {
        putchar(pData[i]);
    }
    fflush(stdout);
    return HAL_OK;
}

/* 
 * Simulated blocking receive. 
 * Since we are in a loop, we check kbhit() inside.
 */
HAL_Status HAL_UART_Receive(uint8_t *pData, uint16_t size, uint32_t timeout) {
    uint32_t start = GetTickCount();
    while (GetTickCount() - start < timeout) {
        if (_kbhit()) {
            *pData = (uint8_t)_getch();
            return HAL_OK;
        }
        Sleep(1);
    }
    return HAL_TIMEOUT;
}

void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state) {
    if (device == LED_GREEN) {
        sim_led = state;
    }
}

int main() {
    printf("=========================================\n");
    printf("      UART SERIAL COMMAND SIMULATOR      \n");
    printf("=========================================\n");
    printf("INSTRUCTIONS:\n");
    printf("- Type commands followed by ENTER.\n");
    printf("- Commands: LED_ON, LED_OFF\n");
    printf("- ESC: Exit simulation.\n");
    printf("-----------------------------------------\n");

    UartController_Init();

    GPIO_PinState last_led = GPIO_PIN_RESET;

    while (!(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
        // Run UART Logic
        UartController_Update();

        // Show LED status indicator on the side if changed
        if (sim_led != last_led) {
            // We use \r and spaces to clear line, but since we are mirroring UART
            // it's better to print LED status in a specific area if possible.
            // For simplicity, let's just use the DEBUG prints in uart_controller.c
            last_led = sim_led;
        }

        Sleep(10);
    }

    printf("\nSimulation terminated.\n");
    return 0;
}
