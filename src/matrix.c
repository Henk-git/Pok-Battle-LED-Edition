#include "matrix.h"
#include <avr/io.h>
#include <util/delay.h>

#define MOSI PB3
#define SCK  PB5
#define CS   PB2

static uint8_t shadow[8];

static void cs_low(void)  { PORTB &= ~(1 << CS); }
static void cs_high(void) { PORTB |=  (1 << CS); }
static void sck_high(void){ PORTB |=  (1 << SCK); }
static void sck_low(void) { PORTB &= ~(1 << SCK); }

void matrix_init(void)
{
    DDRB |= (1 << MOSI) | (1 << SCK) | (1 << CS);
    cs_high();
    sck_low();
}

void matrix_send(uint8_t reg, uint8_t data)
{
    cs_low();

    for (uint8_t i = 8; i; i--)
    {
        if (reg & 0x80)
            PORTB |= (1 << MOSI);
        else
            PORTB &= ~(1 << MOSI);
        reg <<= 1;
        sck_high();
        sck_low();
    }

    for (uint8_t i = 8; i; i--)
    {
        if (data & 0x80)
            PORTB |= (1 << MOSI);
        else
            PORTB &= ~(1 << MOSI);
        data <<= 1;
        sck_high();
        sck_low();
    }

    cs_high();
}

void matrix_setup(void)
{
    matrix_send(0x09, 0x00);  /* decode off */
    matrix_send(0x0A, 0x08);  /* intensity 8/15 */
    matrix_send(0x0B, 0x07);  /* scan limit 0-7 */
    matrix_send(0x0C, 0x01);  /* normal operation */
    matrix_send(0x0F, 0x00);  /* display test off */
    matrix_clear();
}

void matrix_clear(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        shadow[i] = 0x00;
        matrix_send(0x01 + i, 0x00);
    }
}

void matrix_set_row(uint8_t row, uint8_t bitmask)
{
    if (row > 7) return;
    shadow[row] = bitmask;
    matrix_send(0x01 + row, bitmask);
}

void matrix_render(uint8_t frame[8])
{
    for (uint8_t i = 0; i < 8; i++)
    {
        shadow[i] = frame[i];
        matrix_send(0x01 + i, frame[i]);
    }
}

void matrix_blink(uint8_t row, uint8_t times)
{
    if (row > 7) return;

    for (uint8_t t = 0; t < times; t++)
    {
        matrix_send(0x01 + row, 0x00);
        _delay_ms(100);
        matrix_send(0x01 + row, shadow[row]);
        _delay_ms(100);
    }
}