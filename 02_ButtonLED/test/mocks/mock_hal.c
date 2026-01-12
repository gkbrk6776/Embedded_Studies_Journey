#include "hal_gpio.h"
#include "hal_timer.h"

/* 
 * Mock Değişkenleri: Bu değişkenler, gerçek bir mikrodenetleyicideki 
 * Register'ları (Donanım Yazmaçları) simüle eder.
 * led_states[3]: LED'lerin voltaj seviyesini (High/Low) RAM'de tutar.
 */
static GPIO_PinState led_states[3] = {GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_RESET};
static GPIO_PinState button_state = GPIO_PIN_RESET;
static uint32_t current_tick = 0; // Sistemin "UPTIME" süresini milisaniye olarak simüle eder.

/* 
 * HAL IMPLEMENTATIONS (Simulation):
 * Gerçek donanımda bu fonksiyon bir Register'a (örneğin ODR) değer yazar.
 * Burada ise biz sadece bir dizinin (led_states) içindeki değeri değiştiriyoruz.
 */
void HAL_GPIO_WritePin(GPIO_Device device, GPIO_PinState state) {
    if (device <= LED_GREEN) {
        led_states[device] = state;
    }
}

GPIO_PinState HAL_GPIO_ReadPin(GPIO_Device device) {
    if (device == BUTTON_PEDESTRIAN) {
        return button_state;
    }
    return GPIO_PIN_RESET;
}

void HAL_Delay(uint32_t ms) {
    current_tick += ms;
}

uint32_t HAL_GetTick(void) {
    return current_tick;
}

/* 
 * MOCK HELPERS (Test Yardımcıları):
 * Bu fonksiyonlar gerçek HAL'de bulunmaz. Sadece testimiz donanıma "müdahale edebilsin" 
 * diye eklenmiştir (Örn: Butona basılmış gibi davranmak).
 */
void Mock_SetButton(GPIO_PinState state) {
    button_state = state;
}

void Mock_SetTick(uint32_t tick) {
    current_tick = tick;
}

GPIO_PinState Mock_GetLedState(GPIO_Device device) {
    return led_states[device];
}

void Mock_Reset(void) {
    led_states[0] = GPIO_PIN_RESET;
    led_states[1] = GPIO_PIN_RESET;
    led_states[2] = GPIO_PIN_RESET;
    button_state = GPIO_PIN_RESET;
    current_tick = 0;
}
