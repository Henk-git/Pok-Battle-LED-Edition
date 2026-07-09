#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baud);
void uart_print(const char *s);
void uart_println(const char *s);
void uart_print_int(int16_t n);

#endif