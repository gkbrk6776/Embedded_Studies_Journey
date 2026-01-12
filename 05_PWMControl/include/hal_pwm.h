#ifndef HAL_PWM_H
#define HAL_PWM_H

#include <stdint.h>

/* 
 * HAL_PWM_Start: Starts the PWM signal on a specific channel.
 */
void HAL_PWM_Start(uint32_t channel);

/* 
 * HAL_PWM_SetDutyCycle: Adjusts the duty cycle (0-100%).
 * 0: Always OFF
 * 100: Always ON
 */
void HAL_PWM_SetDutyCycle(uint32_t channel, uint8_t duty_cycle);

#endif // HAL_PWM_H
