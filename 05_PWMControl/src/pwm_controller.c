#include "pwm_controller.h"
#include "hal_pwm.h"
#include "hal_adc.h"
#include <stdio.h>

#define LED_CHANNEL 1
#define POT_CHANNEL 0

void PwmController_Init(void) {
    HAL_PWM_Start(LED_CHANNEL);
    HAL_PWM_SetDutyCycle(LED_CHANNEL, 0);
}

void PwmController_Update(void) {
    /* 
     * STEP 1: Read the Potentiometer value (Analog).
     * The value returned is 0 to 1023.
     */
    uint16_t adc_value = HAL_ADC_Read(POT_CHANNEL);

    /* 
     * STEP 2: Map the ADC value to PWM Duty Cycle.
     * ADC is 0-1023, but PWM Duty Cycle is 0-100%.
     * 
     * --- TASK: ---
     * Calculate the 'duty_cycle' percentage.
     * Hint: (adc_value * 100) / 1023
     */
    uint8_t duty_cycle = 0; // [YOUR CODE: Calculate duty cycle here]
    duty_cycle = (adc_value * 100) / 1023; 
    /* 
     * STEP 3: Update the PWM hardware.
     * --- TASK: ---
     * Call HAL_PWM_SetDutyCycle with the calculated duty_cycle.
     */

    HAL_PWM_SetDutyCycle(LED_CHANNEL,duty_cycle);// [YOUR CODE: Call PWM Set function here]
}
