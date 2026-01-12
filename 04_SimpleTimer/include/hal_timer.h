#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include <stdint.h>

/* 
 * Timer Callback Function Pointer Type.
 * This represents a function that will be called when the timer "fires".
 */
typedef void (*TimerCallback)(void);

/* 
 * HAL_Timer_Init: Initialize a hardware timer.
 * period_ms: How often the timer should fire (in milliseconds).
 * callback: The function to call when the timer fires.
 */
void HAL_Timer_Init(uint32_t period_ms, TimerCallback callback);

/* 
 * HAL_Timer_Start: Start the timer counting.
 */
void HAL_Timer_Start(void);

/* 
 * HAL_Timer_Stop: Stop the timer.
 */
void HAL_Timer_Stop(void);

/* 
 * HAL_GetTick: Get system uptime in ms.
 */
uint32_t HAL_GetTick(void);

#endif // HAL_TIMER_H
