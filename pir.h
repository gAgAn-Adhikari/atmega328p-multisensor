#ifndef PIR_H_
#define PIR_H_

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

#define PIR_DDR   DDRD
#define PIR_PIN   PIND
#define PIR_BIT   PD2//port 2 in D

void    pir_init(void);
uint8_t pir_detected(void);   /* returns 1 if motion, 0 if none */

#endif /* PIR_H_ */