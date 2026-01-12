#include "button_controller.h"
#include "hal_gpio.h"
#include "hal_timer.h"
#include <stdio.h>

/* 
 * DEBOUNCE_MS: The time a button must stay stable to be considered "pressed".
 * Mechanical buttons bounce (flip 1-0-1-0 rapidly) for a few milliseconds when pressed.
 */
#define DEBOUNCE_MS 50

static bool led_state = false;
static GPIO_PinState last_button_state = GPIO_PIN_RESET;
static uint32_t last_debounce_tick = 0;
static bool button_pressed = false;

void ButtonController_Init(void) {
    led_state = false;
    last_button_state = GPIO_PIN_RESET;
    last_debounce_tick = 0;
    button_pressed = false;
    HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_RESET);
}

void ButtonController_Update(void) {
    GPIO_PinState current_reading = HAL_GPIO_ReadPin(BUTTON_PEDESTRIAN);
    uint32_t current_time = HAL_GetTick();

    /* 
     * STEP 1: Filter Noise (Debouncing)
     * If the button state changed, reset the debounce timer.
     */
    if (current_reading != last_button_state) {
        last_debounce_tick = current_time;
    }

    /* 
     * STEP 2: Stability Check
     * If enough time (DEBOUNCE_MS) has passed since the last change, 
     * the button is now in a "stable" state.
     */
    if ( (current_time - last_debounce_tick) > DEBOUNCE_MS ) {
        
        // If the stable state is SET (pressed) and we haven't handled this press yet...
        if (current_reading == GPIO_PIN_SET && !button_pressed) {
            
            /* 
             * STEP 3: Toggle LED
             * Flip the led_state and update the physical hardware (or simulation).
             */
            led_state = !led_state;
            HAL_GPIO_WritePin(LED_GREEN, led_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
            
            button_pressed = true; // Mark as pressed to prevent multiple toggles (Rising Edge Detection)
            printf("DEBUG: Button Pressed! LED State: %d\n", led_state);
        }
        
        // If the button is released, reset the press flag
        if (current_reading == GPIO_PIN_RESET) {
            button_pressed = false;
        }
    }

    /* Update last state for the next loop */
    last_button_state = current_reading;
}

bool ButtonController_GetLedState(void) {
    return led_state;
}
