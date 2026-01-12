/* 
 * Header Guards: Prevent the file from being included multiple times, 
 * which would cause "redefinition" errors during compilation. 
 */
#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include <stdint.h>
#include <stdbool.h>

/* 
 * Enum (Enumeration): A user-defined type consisting of named constants.
 * It makes the code readable. Instead of passing '0' or '1', we pass 'GPIO_PIN_SET'.
 */
typedef enum {
    GPIO_PIN_RESET = 0,
    GPIO_PIN_SET = 1
} GPIO_PinState;

/*
 * This enum maps hardware devices to friendly names.
 * In a real project, these would correspond to physical pins on the MCU.
 */
typedef enum {
    LED_RED,
    LED_YELLOW,
    LED_GREEN,
    BUTTON_PEDESTRIAN
} GPIO_Device;

/* 
 * Function Prototypes: These tell the compiler "this function exists somewhere".
 * They define the 'interface'. The actual implementation is in a .c file.
 */
void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_Device device);

#endif // HAL_GPIO_H
