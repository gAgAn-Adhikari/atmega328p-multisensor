/*
 * moisture.h
 * Author: Gagan
 * Description:
 *   Moisture sensor driver using ADC on ATmega328P.
 */

#ifndef MOISTURE_H_
#define MOISTURE_H_

#include <avr/io.h>
#include "adc.h"

/* Moisture sensor connected to AC5 (A5) */
#define MOIST_CHANNEL  5

uint16_t moisture_raw(void);
uint8_t  moisture_percent(void);

#endif /* MOISTURE_H_ */
