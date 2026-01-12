#ifndef HAL_ADC_H
#define HAL_ADC_H

#include <stdint.h>

/* 
 * HAL_ADC_Read: Reads an analog value from a channel (e.g., Potentiometer).
 * Returns a value from 0 to 1023 (10-bit resolution).
 */
uint16_t HAL_ADC_Read(uint32_t channel);

#endif // HAL_ADC_H
