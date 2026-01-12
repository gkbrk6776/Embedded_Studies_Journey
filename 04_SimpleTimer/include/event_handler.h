#ifndef EVENT_HANDLER_H
#define EVENT_HANDLER_H

#include <stdint.h>
#include <stdbool.h>

/* 
 * EventHandler_Init: Setup the timers and logical state.
 */
void EventHandler_Init(void);

/* 
 * EventHandler_GetEventCount: Return how many times the event fired.
 */
uint32_t EventHandler_GetEventCount(void);

/* 
 * EventHandler_GetLedState: Return current LED state.
 */
bool EventHandler_GetLedState(void);

#endif // EVENT_HANDLER_H
