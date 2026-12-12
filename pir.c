#include "pir.h"

void pir_init(void) {
	PIR_DDR &= ~(1 << PIR_BIT);   // PD2 as input "PORTD |= (1 << PD2)" is not used because pir have pull up(pin is already high)
}

uint8_t pir_detected(void)
{
	// Read the PIR sensor pin
	if (PIR_PIN & (1 << PIR_BIT))
	{
		return 1;   // Motion detected
	}
	else
	{
		return 0;   // No motion
	}
}
