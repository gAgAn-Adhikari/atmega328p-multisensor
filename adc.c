#include "adc.h"

void adc_init(void) {
	ADMUX  = (1 << REFS0);  // AVcc reference//(1<<1)
	ADCSRA = (1 << ADEN) |(1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);  // prescaler = 128, bits (ADEN// means ADC Enable = 7, ADPS2=ADPS1=ADPS0=1)

	ADMUX = (ADMUX & 0xF0) | LM35_CHANNEL;
	ADCSRA |= (1 << ADSC);// start conversion
	while (ADCSRA & (1 << ADSC));//
}


uint16_t adc_read(uint8_t ch) {
    ADMUX   = (ADMUX & 0xF0) | (ch & 0x0F);
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

/*
  LM35 reads from A0
  LM35 output: 10 mV per °C 
  ADC step   : 5000 mV / 1024 steps = 4.8828 mV/step
  temp °C    : ADC * 4.8828 / 10
             = ADC * 500.0 / 1024
 */
float lm35_read(void) {
    uint16_t raw = adc_read(LM35_CHANNEL);
    return raw * (500.0f / 1024.0f);
}