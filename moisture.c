/*
 * moisture.c
 *
 * Created: 5/27/2026 12:26:07 PM
 *  Author: gagan
 */ 
#include "moisture.h"


// Returns raw ADC value (0–1023)

uint16_t moisture_raw(void)
{
    return adc_read(MOIST_CHANNEL);//going to adc read function getting reading from the sensor to port A5
}

/*
    Dry : 900–1023
    Wet : 300–500
    1023 : 0%
    300  : 100%
 */
uint8_t moisture_percent(void)
{
    uint16_t raw = moisture_raw();//reading the value

    if (raw > 1023) raw = 1023;//if overflow make it 1023
    if (raw < 300)  raw = 300;//if less then 300 because 0-200 is most of the time noise so I made 300 equivalent to 0

    uint16_t range = 1023 - 300;//total value 
    uint16_t scaled = 1023 - raw;//finding obtain value

    return ((scaled * 100) / range);
}
