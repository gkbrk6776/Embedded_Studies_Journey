#include <stdio.h>
#include <windows.h>
#include "hal_timer.h"
#include "hal_gpio.h"
#include "event_handler.h"

static TimerCallback registered_cb = NULL;
static uint32_t period = 0;
static bool running = false;
static GPIO_PinState sim_led = GPIO_PIN_RESET;

/* --- SIMULATED HAL --- */

void HAL_Timer_Init(uint32_t period_ms, TimerCallback callback) {
    period = period_ms;
    registered_cb = callback;
}

void HAL_Timer_Start(void) {
    running = true;
}

void HAL_Timer_Stop(void) {
    running = false;
}

void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state) {
    if (device == LED_GREEN) {
        sim_led = state;
    }
}

uint32_t HAL_GetTick(void) {
    return GetTickCount();
}

int main() {
    printf("=========================================\n");
    printf("   TIMER EVENT INTERRUPT SIMULATOR       \n");
    printf("=========================================\n");
    printf("The simulator will trigger the callback\n");
    printf("every 1000ms using a system timer.\n");
    printf("Press ESC to exit.\n");
    printf("-----------------------------------------\n");

    EventHandler_Init();

    uint32_t last_fire_time = GetTickCount();

    while (!(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
        uint32_t now = GetTickCount();
        
        // Simulate a hardware timer interrupt firing
        if (running && (now - last_fire_time >= period)) {
            if (registered_cb) {
                registered_cb();
            }
            last_fire_time = now;
            
            // Visual feedback
            printf("\r[ SYSTEM TIME: %u ms ]  [ LED: %s ]  [ EVENTS: %u ]", 
                   now, 
                   (sim_led == GPIO_PIN_SET) ? "ON " : "OFF",
                   EventHandler_GetEventCount());
            fflush(stdout);
        }
        
        Sleep(10); // Don't peg the CPU
    }

    printf("\nSimulation finished.\n");
    return 0;
}
