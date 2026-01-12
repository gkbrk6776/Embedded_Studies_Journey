#include "event_handler.h"
#include "hal_timer.h"
#include "hal_gpio.h"
#include <stdio.h>

static uint32_t event_count = 0;
static bool led_state = false;

/* 
 * Timer_Callback: This function is executed by the "Hardware" (Timer interrupt).
 * 
 * --- TASK: ---
 * 1. Increment the 'event_count'.
 * 2. Toggle the 'led_state'.
 * 3. Update the physical LED using HAL_GPIO_WritePin.
 */
static void MyTimer_Callback(void) {
    // [YOUR CODE GOES HERE]
    event_count++;
    led_state = !led_state;
    HAL_GPIO_WritePin(LED_GREEN, led_state);     
    
    printf("DEBUG: Timer Interrupted! Event #%u\n", event_count);
}

void EventHandler_Init(void) {
    event_count = 0;
    led_state = false;
    
    /* 
     * Initialize timer with 1000ms (1 second) period.
     * We pass our function pointer 'MyTimer_Callback' to the driver.
     */
    HAL_Timer_Init(1000, MyTimer_Callback);
    HAL_Timer_Start();
}

uint32_t EventHandler_GetEventCount(void) {
    return event_count;
}

bool EventHandler_GetLedState(void) {
    return led_state;
}
