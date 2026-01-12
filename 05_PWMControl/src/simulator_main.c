#include <stdio.h>
#include <windows.h>
#include "hal_pwm.h"
#include "hal_adc.h"
#include "pwm_controller.h"

static uint8_t current_duty = 0;
static uint16_t virtual_pot = 512; // Start at middle (0-1023)

/* --- SIMULATED HAL --- */

void HAL_PWM_Start(uint32_t channel) {
    (void)channel;
}

void HAL_PWM_SetDutyCycle(uint32_t channel, uint8_t duty_cycle) {
    (void)channel;
    current_duty = duty_cycle;
}

uint16_t HAL_ADC_Read(uint32_t channel) {
    (void)channel;
    return virtual_pot;
}

int main() {
    printf("=========================================\n");
    printf("      PWM & POTENTIOMETER SIMULATOR      \n");
    printf("=========================================\n");
    printf("CONTROL:\n");
    printf("- LEFT ARROW:  Decrease Potentiometer\n");
    printf("- RIGHT ARROW: Increase Potentiometer\n");
    printf("- ESC:         Exit\n\n");
    printf("The LED brightness (stars) will change based on Duty Cycle.\n");
    printf("-----------------------------------------\n");

    PwmController_Init();

    uint16_t last_pot = 0xFFFF;
    uint8_t last_duty = 0xFF;

    while (!(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
        // Adjust virtual potentiometer with keys
        if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
            if (virtual_pot >= 10) virtual_pot -= 10;
            else virtual_pot = 0;
        }
        if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
            if (virtual_pot <= 1013) virtual_pot += 10;
            else virtual_pot = 1023;
        }

        PwmController_Update();

        // Visual feedback
        if (virtual_pot != last_pot || current_duty != last_duty) {
            printf("\rPOT: %4u | DUTY: %3u%% | LED: [", virtual_pot, current_duty);
            
            int num_stars = current_duty / 5; // 20 stars max
            for(int i=0; i<20; i++) {
                if (i < num_stars) printf("*");
                else printf(" ");
            }
            printf("]");
            fflush(stdout);
            
            last_pot = virtual_pot;
            last_duty = current_duty;
        }

        Sleep(20); 
    }

    printf("\nSimulation finished.\n");
    return 0;
}
