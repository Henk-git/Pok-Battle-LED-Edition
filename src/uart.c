#include "uart.h"
#include <avr/io.h>
#include <stdint.h>

void uart_init(uint32_t baud)
{
    uint16_t ubrr = (F_CPU / 8 / baud) - 1;

    UCSR0A |= (1 << U2X0);
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;
    UCSR0B |= (1 << TXEN0) | (1 << RXEN0);
    UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_print(const char *s)
{
    while (*s)
    {
        loop_until_bit_is_set(UCSR0A, UDRE0);
        UDR0 = *s++;
    }
}

void uart_println(const char *s)
{
    uart_print(s);
    loop_until_bit_is_set(UCSR0A, UDRE0);
    UDR0 = '\r';
    loop_until_bit_is_set(UCSR0A, UDRE0);
    UDR0 = '\n';
}

void uart_print_int(int16_t n)
{
    char buf[7];
    char *p = buf + sizeof(buf) - 1;
    uint8_t neg = 0;

    *p = '\0';

    if (n < 0)
    {
        neg = 1;
        n = -n;
    }

    do
    {
        *--p = (char)(n % 10) + '0';
        n /= 10;
    } while (n);

    if (neg)
        *--p = '-';

    uart_print(p);
}