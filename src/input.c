#include "input.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile uint8_t btn_flag;

// ADC initialisieren: AVcc, Prescaler 64 (250 kHz)
void adc_init(void)
{
    ADMUX = (1 << REFS0);               // AVcc als Referenz
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);  // Enable, Prescaler 64
}

// ADC-Wert blockierend von einem Kanal lesen
uint16_t adc_read(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    ADCSRA |= (1 << ADSC);              // Wandlung starten
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

// Joystick-Richtung anhand ADC-Schwellwerten ermitteln
uint8_t joystick_direction(void)
{
    uint16_t val = adc_read(0);
    if (val < 300)  return LEFT;
    if (val > 724)  return RIGHT;
    return CENTER;
}

// ISR: Button an INT0 (fallende Flanke)
ISR(INT0_vect)
{
    btn_flag = 1;
}

// INT0 konfigurieren: Pull-up, fallende Flanke, Interrupt aktivieren
void button_init(void)
{
    DDRD &= ~(1 << PD2);                // PD2 als Eingang
    PORTD |= (1 << PD2);                // Interner Pull-up
    EICRA |= (1 << ISC01);              // Fallende Flanke
    EIMSK |= (1 << INT0);               // INT0 freigeben
    sei();
}

// Button-Flag auslesen und zurücksetzen
uint8_t button_pressed(void)
{
    uint8_t ret = btn_flag;
    btn_flag = 0;
    return ret;
}