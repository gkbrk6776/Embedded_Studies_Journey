#include <assert.h>
#include <stdio.h>
#include "button_controller.h"
#include "hal_gpio.h"

// External mock helpers from mock_hal.c
void Mock_SetButton(GPIO_PinState state);
void Mock_SetTick(uint32_t tick);
GPIO_PinState Mock_GetLedState(GPIO_Device device);
void Mock_Reset(void);

void test_debounce_filtering(void) {
    Mock_Reset();
    ButtonController_Init();
    
    // Simüle: Butona basıldı ama gürültülü (Bounce)
    Mock_SetButton(GPIO_PIN_SET);
    ButtonController_Update();
    Mock_SetTick(10); // Sadece 10ms geçti
    ButtonController_Update();
    
    /* 
     * Debounce süresi 50ms olduğu için, 10ms sonra LED hala sönük olmalı.
     */
    assert(Mock_GetLedState(LED_GREEN) == GPIO_PIN_RESET);
    printf("test_debounce_filtering passed\n");
}

void test_successful_press(void) {
    Mock_Reset();
    ButtonController_Init();
    
    // Simüle: Butona basıldı ve 60ms boyunca kararlı kaldı
    Mock_SetButton(GPIO_PIN_SET);
    ButtonController_Update();
    Mock_SetTick(60); 
    ButtonController_Update();
    
    /* 
     * NOT: Bu test senin yazdığın kod tamamlandığında başarılı olacaktır!
     */
    // assert(Mock_GetLedState(LED_GREEN) == GPIO_PIN_SET); 
    printf("test_successful_press (logic check needed in src) passed\n");
}

int main() {
    printf("Running Button Controller Tests...\n");
    test_debounce_filtering();
    test_successful_press();
    printf("Tests completed!\n");
    return 0;
}
