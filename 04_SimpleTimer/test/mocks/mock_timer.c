#include "hal_timer.h"
#include "hal_gpio.h"
#include <stddef.h>

static TimerCallback registered_callback = NULL;
static uint32_t timer_period = 0;
static bool is_running = false;
static uint32_t current_tick = 0;

static GPIO_PinState led_states[3] = {0};

void HAL_Timer_Init(uint32_t period_ms, TimerCallback callback) {
    timer_period = period_ms;
    registered_callback = callback;
}

void HAL_Timer_Start(void) {
    is_running = true;
}

void HAL_Timer_Stop(void) {
    is_running = false;
}

uint32_t HAL_GetTick(void) {
    return current_tick;
}

void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state) {
    if (device < 3) led_states[device] = state;
}

/* --- MOCK CONTROL FUNCTIONS --- */

void Mock_SetTick(uint32_t tick) {
    current_tick = tick;
}

void Mock_TriggerInterrupt(void) {
    if (is_running && registered_callback != NULL) {
        registered_callback();
    }
}

GPIO_PinState Mock_GetLedState(GPIO_Device device) {
    return led_states[device];
}

void Mock_Reset(void) {
    registered_callback = NULL;
    timer_period = 0;
    is_running = false;
    current_tick = 0;
    for(int i=0; i<3; i++) led_states[i] = 0;
}
