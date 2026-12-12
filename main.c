/*
 * File: main.c
 * Author: Gagan Adhikari
 * Created: 24 May 2026
 * Last Modified: 27 May 2026
 * Description:
 *      LM35, PIR, Moisture Sensor.
 */

#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#include "lcd.h"
#include "adc.h"
#include "pir.h"
#include "moisture.h"


#define MODE_LM35    0//modes
#define MODE_PIR     1
#define MODE_MOIST   2

// Buttons PD3, PD4, PD5
#define BTN_DDR   DDRD
#define BTN_PORT  PORTD
#define BTN_PIN   PIND
#define BTN1      PD3
#define BTN2      PD4
#define BTN3      PD5

static void btn_init(void) {
    BTN_DDR  &= ~((1 << BTN1) | (1 << BTN2) | (1 << BTN3));//setting pin mode for input
    BTN_PORT |=  ((1 << BTN1) | (1 << BTN2) | (1 << BTN3));//for output
}

static uint8_t btn_pressed(uint8_t bit) 
{
    if (!(BTN_PIN & (1 << bit))) {//pressed or not if pressed then low else high due to pull up  
        _delay_ms(25);//wait for 25ms
        if (!(BTN_PIN & (1 << bit))) {// check if still pressed (meaning low), if it is not low (not pressed)  
            while (!(BTN_PIN & (1 << bit)));// check again
            _delay_ms(25);
            return 1;//if low then send 1
        }
    }
    return 0;//if not low then send 0
}

// leds + buzzer
#define ALERT_DDR   DDRC
#define ALERT_PORT  PORTC
#define LED_RED     PC1
#define LED_BLUE    PC2
#define BUZZER      PC4

#define TEMP_HIGH   35.0f
#define TEMP_LOW    10.0f

static void alert_init(void) {
    ALERT_DDR |= (1 << LED_RED) | (1 << LED_BLUE) | (1 << BUZZER);//initialization of alert(leds and passive buzzer)
}

static void led_red(void) {
    ALERT_PORT |=  (1 << LED_RED);//setting up red for output
    ALERT_PORT &= ~(1 << LED_BLUE);
}

static void led_blue(void) {
    ALERT_PORT |=  (1 << LED_BLUE);//setting up blue for output 
    ALERT_PORT &= ~(1 << LED_RED);
}

static void buzzer_off(void) {
    ALERT_PORT &= ~(1 << BUZZER);//setting up buzzer and turning it off 
}

static void play_tone(uint16_t duration_ms)
{
    for (uint16_t i = 0; i < duration_ms; i++) {
        ALERT_PORT |=  (1 << BUZZER);
        _delay_ms(1);
        ALERT_PORT &= ~(1 << BUZZER);
        _delay_ms(1);
    }
}

static void police_siren_woop(void)
{
    play_tone(150);
    _delay_ms(100);
    play_tone(150);
}

static void lcd_row0(const char *s) {
    lcd_putcmd(LCD_SET_CURSOR | FIRST_ROW);
    lcd_puts((uint8_t *)s);
}

static void lcd_row1(const char *s) {
    lcd_putcmd(LCD_SET_CURSOR | SECOND_ROW);
    lcd_puts((uint8_t *)s);
}

static void show_banner(const char *name) {
    lcd_putcmd(LCD_CLEAR);
    _delay_ms(4);
    lcd_row0(name);
    lcd_row1("                ");
    _delay_ms(800);
}


static void show_lm35(void)
{
    float temp = lm35_read();
    int whole = (int)temp;
    int decimal = (int)((temp - whole) * 10);

    char row[17];
    snprintf(row, sizeof(row), "Temp:%2d.%1d %cC", whole, decimal, 0xDF);

    lcd_row0(row);
    lcd_row1("Celsius Mode");

    if (temp >= TEMP_HIGH || temp <= TEMP_LOW) {
        led_red();
        police_siren_woop();
    } else {
        led_blue();
        buzzer_off();
    }
}

/* PIR Screen */
static void show_pir(void)
{
    lcd_row0("PIR Sensor");

    if (pir_detected()) {
        lcd_row1("Motion: YES!!");
        led_red();
        police_siren_woop();
    } else {
        lcd_row1("Motion: none");
        led_blue();
        buzzer_off();
    }
}

/* Moisture Sensor Screen */
static void show_moisture(void)
{
    uint16_t raw = moisture_raw();
    uint8_t percent = moisture_percent();

    char row0[17];
    char row1[17];

    snprintf(row0, sizeof(row0), "Moist:%3u%%      ", percent);
    snprintf(row1, sizeof(row1), "Raw:%4u         ", raw);

    lcd_row0(row0);
    lcd_row1(row1);

    if (percent < 30) {
        led_red();
        police_siren_woop();
    } else {
        led_blue();
        buzzer_off();
    }
}

int main(void)
{
    lcd_init();
    adc_init();
    pir_init();
    alert_init();
    btn_init();

    uint8_t mode = MODE_LM35;//starting mode

    lcd_row0("  Sensor Board  ");
    lcd_row1("  Starting...   ");
    _delay_ms(1500);

    show_banner(">> LM35 Mode << ");

    while (1)
    {
        if (btn_pressed(BTN1) && mode != MODE_LM35) {//checking if button is pressed or not and if it is in the same mode or not 
            mode = MODE_LM35;
            show_banner(">> LM35 Mode << ");
        }
        else if (btn_pressed(BTN2) && mode != MODE_PIR) {
            mode = MODE_PIR;
            show_banner(">> PIR  Mode << ");
        }
        else if (btn_pressed(BTN3) && mode != MODE_MOIST) {
            mode = MODE_MOIST;
            show_banner(">> Moist Mode << ");
        }

        if (mode == MODE_LM35) {//checking modes then show the system
            show_lm35();
        }
        else if (mode == MODE_PIR) {
            show_pir();
        }
        else {
            show_moisture();
        }
    }
}
