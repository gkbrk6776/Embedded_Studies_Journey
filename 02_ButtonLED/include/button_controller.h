#ifndef BUTTON_CONTROLLER_H
#define BUTTON_CONTROLLER_H

#include <stdbool.h>

/* 
 * ButtonController_Init: Sistemi başlangıç durumuna getirir.
 */
void ButtonController_Init(void);

/* 
 * ButtonController_Update: Ana döngüde çağrılır. 
 * Butonu okur, debounce yapar ve LED'i yönetir.
 */
void ButtonController_Update(void);

/* 
 * ButtonController_GetLedState: Testler için LED durumunu döndürür.
 */
bool ButtonController_GetLedState(void);

#endif // BUTTON_CONTROLLER_H
