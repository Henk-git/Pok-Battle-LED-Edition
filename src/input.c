#include "input.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile uint8_t btn_flag;

void adc_init(void)
{
    ADMUX = (1 << REFS0);               /* AVcc reference */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);  /* enable, prescaler 64 */
}

uint16_t adc_read(uint8_t channel)
{
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

uint8_t joystick_direction(void)
{
    uint16_t val = adc_read(0);
    if (val < 300)  return LEFT;
    if (val > 724)  return RIGHT;
    return CENTER;
}

ISR(INT0_vect)
{
    btn_flag = 1;
}

void button_init(void)
{
    DDRD &= ~(1 << PD2);                /* PD2 input */
    PORTD |= (1 << PD2);                /* pull-up */
    EICRA |= (1 << ISC01);              /* falling edge */
    EIMSK |= (1 << INT0);               /* enable INT0 */
    sei();
}

uint8_t button_pressed(void)
{
    uint8_t ret = btn_flag;
    btn_flag = 0;
    return ret;
}