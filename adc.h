/*
 * adc.h
 * Author: Gagan
 * Last updated: 2026-05-18
 * Description:
 *   Header file for ADC driver on ATmega328P.
 *   Provides initialization and analog read functions.
 */

#ifndef ADC_H_
#define ADC_H_

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

//LM35 wired to (A0)
#define LM35_CHANNEL  0

void     adc_init(void);
uint16_t adc_read(uint8_t ch);
float    lm35_read(void);      // no argument reads sensor directly

#endif /* ADC_H_ */