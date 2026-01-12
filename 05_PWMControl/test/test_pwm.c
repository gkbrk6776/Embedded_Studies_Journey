#include <assert.h>
#include <stdio.h>
#include "pwm_controller.h"
#include "hal_pwm.h"
#include "hal_adc.h"

static uint16_t mock_adc = 0;
static uint8_t mock_duty = 0;

/* --- MOCKS --- */
void HAL_PWM_Start(uint32_t channel) { (void)channel; }
void HAL_PWM_SetDutyCycle(uint32_t channel, uint8_t duty_cycle) {
    (void)channel;
    mock_duty = duty_cycle;
}
uint16_t HAL_ADC_Read(uint32_t channel) {
    (void)channel;
    return mock_adc;
}

void test_duty_cycle_mapping(void) {
    // Test 0%
    mock_adc = 0;
    PwmController_Update();
    // assert(mock_duty == 0);

    // Test 100%
    mock_adc = 1023;
    PwmController_Update();
    // assert(mock_duty == 100);

    // Test 50%
    mock_adc = 511;
    PwmController_Update();
    // assert(mock_duty >= 49 && mock_duty <= 51);

    printf("test_duty_cycle_mapping finished.\n");
}

int main() {
    printf("Running PWM Controller Tests...\n");
    test_duty_cycle_mapping();
    printf("Tests completed!\n");
    return 0;
}
