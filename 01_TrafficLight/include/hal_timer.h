#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include <stdint.h>

/* 
 * HAL_Delay: İşlemciyi belirtilen milisaniye kadar bekletir (Blocking delay).
 */
void HAL_Delay(uint32_t ms);

/* 
 * HAL_GetTick: Sistemin açılışından itibaren geçen süreyi milisaniye cinsinden döndürür.
 * Zaman bazlı (Time-based logic) işlemler için çok önemlidir.
 */
uint32_t HAL_GetTick(void);

#endif // HAL_TIMER_H
