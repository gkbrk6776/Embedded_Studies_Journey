#include "traffic_light.h"
#include "hal_gpio.h"
#include "hal_timer.h"
#include <stdio.h>

/*
 * 'static' variables in C:
 * 1. Inside a file, 'static' means "this variable is private to this file".
 *    It cannot be accessed by other .c files (Encapsulation).
 * 2. It keeps its value between function calls.
 */
static TrafficState currentState = STATE_RED;
static uint32_t lastStateChangeTick = 0;

/* 
 * Macro Definitions (#define): Text replacement.
 * Usually used for constants like delays or hardware addresses.
 */
#define RED_DURATION 5000
#define YELLOW_DURATION 2000
#define GREEN_DURATION 5000

void TrafficLight_Init(void) {
    currentState = STATE_RED;
    lastStateChangeTick = HAL_GetTick();
    
    HAL_GPIO_WritePin(LED_RED, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_YELLOW, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_RESET);
}

void TrafficLight_Process(void) {
    uint32_t currentTick = HAL_GetTick();
    
    // Check pedestrian button
    if (currentState == STATE_GREEN && HAL_GPIO_ReadPin(BUTTON_PEDESTRIAN) == GPIO_PIN_SET) {
        printf("DEBUG: Pedestrian button pressed, switching to YELLOW\n");
        currentState = STATE_YELLOW;
        lastStateChangeTick = currentTick;
        HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(LED_YELLOW, GPIO_PIN_SET);
        return;
    }

    switch (currentState) {
        case STATE_RED:
            if (currentTick - lastStateChangeTick >= RED_DURATION) {
                printf("DEBUG: RED -> GREEN transition\n");
                currentState = STATE_GREEN;
                lastStateChangeTick = currentTick;
                HAL_GPIO_WritePin(LED_RED, GPIO_PIN_RESET);
                HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_SET);
            }
            break;
            
        case STATE_YELLOW:
            if (currentTick - lastStateChangeTick >= YELLOW_DURATION) {
                currentState = STATE_RED;
                lastStateChangeTick = currentTick;
                HAL_GPIO_WritePin(LED_YELLOW, GPIO_PIN_RESET);
                HAL_GPIO_WritePin(LED_RED, GPIO_PIN_SET);
            }
            break;
            
        case STATE_GREEN:
            if (currentTick - lastStateChangeTick >= GREEN_DURATION) {
                currentState = STATE_YELLOW;
                lastStateChangeTick = currentTick;
                HAL_GPIO_WritePin(LED_GREEN, GPIO_PIN_RESET);
                HAL_GPIO_WritePin(LED_YELLOW, GPIO_PIN_SET);
            }
            break;
    }
}

TrafficState TrafficLight_GetState(void) {
    return currentState;
}
