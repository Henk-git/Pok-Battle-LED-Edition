#ifndef MATRIX_H
#define MATRIX_H

#include <stdint.h>

void matrix_init(void);
void matrix_send(uint8_t reg, uint8_t data);
void matrix_setup(void);
void matrix_clear(void);
void matrix_set_row(uint8_t row, uint8_t bitmask);
void matrix_render(uint8_t frame[8]);
void matrix_blink(uint8_t row, uint8_t times);

#endif