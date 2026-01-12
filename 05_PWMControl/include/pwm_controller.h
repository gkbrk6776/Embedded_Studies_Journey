#ifndef PWM_CONTROLLER_H
#define PWM_CONTROLLER_H

#include <stdint.h>

/* 
 * PwmController_Init: Initializes PWM and sensors.
 */
void PwmController_Init(void);

/* 
 * PwmController_Update: Reads ADC and updates PWM duty cycle.
 */
void PwmController_Update(void);

#endif // PWM_CONTROLLER_H
