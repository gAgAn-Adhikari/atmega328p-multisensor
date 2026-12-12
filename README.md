# ATmega328P Multisensor Monitor

AVR C firmware for an ATmega328P sensor monitor with three selectable modes: LM35 temperature, PIR motion, and soil moisture. Readings are shown on a 16x2 HD44780-compatible LCD, with LED and buzzer alerts for configured thresholds.

## Features

- LM35 temperature reading on ADC0 / A0
- PIR motion detection on PD2
- Analog soil-moisture reading on ADC5 / A5
- Three active-low buttons select the display mode
- Red/blue LED status and buzzer alerts
- LCD driven in 4-bit mode

## Hardware and pin map

The firmware is configured for an ATmega328P running at 16 MHz.

| Component | ATmega328P connection |
| --- | --- |
| LCD RS | PB0 |
| LCD Enable | PB1 |
| LCD D4-D7 | PB2-PB5 |
| LCD RW | GND |
| LM35 output | A0 / ADC0 |
| Soil-moisture analog output | A5 / ADC5 |
| PIR output | PD2 |
| Mode buttons 1-3 | PD3, PD4, PD5 (active low; internal pull-ups enabled) |
| Red LED | PC1 |
| Blue LED | PC2 |
| Buzzer | PC4 |

Use appropriate current-limiting resistors for LEDs and verify sensor voltage ranges before connecting them to the MCU. The moisture percentage is a simple ADC mapping; calibrate it for the specific probe and soil conditions.

## Build

Install `avr-gcc` and AVR libc, then run from the repository root:

```sh
avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -std=c11 -Wall -Wextra \
  -o multisensor.elf main.c adc.c pir.c moisture.c lcd.c
avr-objcopy -O ihex -R .eeprom multisensor.elf multisensor.hex
```

Flash `multisensor.hex` with a compatible programmer and your preferred AVR programming tool.

## LCD driver attribution

The original attribution in `lcd.c` and `lcd.h` is retained. The driver is included with permission.