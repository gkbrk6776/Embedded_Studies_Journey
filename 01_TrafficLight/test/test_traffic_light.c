/* 
 * UNIT TESTING:
 * Unit test, bir fonksiyonun (birim) beklenen işi yapıp yapmadığını 
 * kontrol eden küçük bir programdır. 
 */

#include <assert.h> // assert() fonksiyonu için: Kodun bir noktasındaki şartın doğruluğunu kontrol eder.
#include <stdio.h>
#include "traffic_light.h"
#include "hal_gpio.h"

/* Dışarıdaki Mock yardımcı fonksiyonlarını burada bildiriyoruz (extern gibi) */
void Mock_SetButton(GPIO_PinState state);
void Mock_SetTick(uint32_t tick);
GPIO_PinState Mock_GetLedState(GPIO_Device device);
void Mock_Reset(void);

void test_initial_state(void) {
    Mock_Reset();      // Her testten önce sanal donanımı sıfırlıyoruz.
    TrafficLight_Init();
    
    /* assert: "Eğer durum RED değilse programı burada durdur ve hata ver" demektir. */
    assert(TrafficLight_GetState() == STATE_RED);
    assert(Mock_GetLedState(LED_RED) == GPIO_PIN_SET);
    assert(Mock_GetLedState(LED_YELLOW) == GPIO_PIN_RESET);
    assert(Mock_GetLedState(LED_GREEN) == GPIO_PIN_RESET);
    printf("test_initial_state passed\n");
}

void test_transition_red_to_green(void) {
    Mock_Reset();
    TrafficLight_Init();
    Mock_SetTick(5000); // Wait for RED_DURATION
    TrafficLight_Process();
    
    assert(TrafficLight_GetState() == STATE_GREEN);
    assert(Mock_GetLedState(LED_RED) == GPIO_PIN_RESET);
    assert(Mock_GetLedState(LED_GREEN) == GPIO_PIN_SET);
    printf("test_transition_red_to_green passed\n");
}

void test_pedestrian_button(void) {
    Mock_Reset();
    TrafficLight_Init();
    Mock_SetTick(5000);
    TrafficLight_Process(); // Transition to Green
    assert(TrafficLight_GetState() == STATE_GREEN);
    
    Mock_SetButton(GPIO_PIN_SET);
    TrafficLight_Process();
    assert(TrafficLight_GetState() == STATE_YELLOW);
    assert(Mock_GetLedState(LED_GREEN) == GPIO_PIN_RESET);
    assert(Mock_GetLedState(LED_YELLOW) == GPIO_PIN_SET);
    printf("test_pedestrian_button passed\n");
}

/* 
 * MAIN: Test dosyasındaki asıl giriş noktası. 
 * Gerçek gömülü sistemde main() sonsuz döngüye girerken, 
 * Test main() fonksiyonu testleri çalıştırıp rapor verip kapanır.
 */
int main() {
    printf("Running Traffic Light Tests...\n");
    test_initial_state();
    test_transition_red_to_green();
    test_pedestrian_button();
    printf("All tests passed!\n");
    return 0;
}
