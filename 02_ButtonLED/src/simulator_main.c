#include <stdio.h>
#include <windows.h>
#include <stdbool.h>
#include "hal_gpio.h"
#include "hal_timer.h"
#include "button_controller.h"

/* 
 * SIMULATION VARIABLES
 * These behave like physical pin states inside a microcontroller.
 */
static GPIO_PinState virtual_led = GPIO_PIN_RESET;
static uint32_t start_time = 0;

/* --- HAL IMPLEMENTATIONS (For Windows Console Application) --- */

void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state) {
    if (device == LED_GREEN) {
        virtual_led = state;
    }
}

GPIO_PinState HAL_GPIO_ReadPin(GPIO_Device device) {
    if (device == BUTTON_PEDESTRIAN) {
        /*
         * Check if 'B' key is pressed.
         * 0x8000: The key is currently pressed (High bit set).
         */
        if (GetAsyncKeyState('B') & 0x8000) {
            return GPIO_PIN_SET;
        }
    }
    return GPIO_PIN_RESET;
}

uint32_t HAL_GetTick(void) {
    return GetTickCount() - start_time;
}

void HAL_Delay(uint32_t ms) {
    Sleep(ms);
}

/* --- MAIN PROGRAM (Super Loop) --- */

int main() {
    start_time = GetTickCount();
    
    printf("=========================================\n");
    printf("     INTERACTIVE EMBEDDED SIMULATOR      \n");
    printf("=========================================\n");
    printf("USAGE:\n");
    printf("- HOLD 'B' key: Simulate button press.\n");
    printf("- RELEASE 'B' key: Simulate button release.\n");
    printf("- EXIT: Press 'ESC' key.\n\n");
    printf("Debounce Time: 50ms (Set in DEBOUNCE_MS)\n");
    printf("-----------------------------------------\n");

    ButtonController_Init();

    GPIO_PinState last_drawn_led = GPIO_PIN_RESET;
    GPIO_PinState last_drawn_button = GPIO_PIN_RESET;

    while (!(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
        // 1. Execute the embedded logic
        ButtonController_Update();

        // 2. Visualization (Only print on change)
        GPIO_PinState current_button = (GetAsyncKeyState('B') & 0x8000) ? GPIO_PIN_SET : GPIO_PIN_RESET;
        
        if (current_button != last_drawn_button || virtual_led != last_drawn_led) {
            printf("\r[ PHYSICAL BUTTON: %s ]  [ LOGICAL LED: %s ]          ", 
                   (current_button == GPIO_PIN_SET) ? "PRESSED " : "RELEASED",
                   (virtual_led == GPIO_PIN_SET) ? "--- ON ---" : "   OFF    ");
            fflush(stdout);
            
            last_drawn_button = current_button;
            last_drawn_led = virtual_led;
        }

        // Delay to prevent 100% CPU usage
        Sleep(10); 
    }

    printf("\n\nSimulation terminated.\n");
    return 0;
}
