#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

#define LEFT   0
#define RIGHT  1
#define CENTER 2

void adc_init(void);
uint16_t adc_read(uint8_t channel);
uint8_t joystick_direction(void);
void button_init(void);
uint8_t button_pressed(void);

#endif