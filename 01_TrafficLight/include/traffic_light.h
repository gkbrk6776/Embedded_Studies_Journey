#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

/* 
 * TrafficState: Trafik ışığının sahip olabileceği durumlar (Machine States).
 * Bu enum, sistemin hangi lambayı yakacağını belirlemek için kullanılır.
 */
typedef enum {
    STATE_RED,
    STATE_YELLOW,
    STATE_GREEN
} TrafficState;

/* 
 * TrafficLight_Init: Sistemi başlangıç durumuna (genellikle KIRMIZI) getirir.
 * Donanım başlatıldıktan hemen sonra bir kez çağrılmalıdır.
 */
void TrafficLight_Init(void);

/* 
 * TrafficLight_Process: Ana döngü (Main Loop) içinde sürekli çağrılır.
 * Zaman kontrolünü yapar ve durum geçişlerini (Transition) yönetir.
 */
void TrafficLight_Process(void);

/* 
 * TrafficLight_GetState: Mevcut durumu sorgulamak için kullanılır (Debugging/Testing).
 */
TrafficState TrafficLight_GetState(void);

#endif // TRAFFIC_LIGHT_H
