# PokéBattle – LED Edition
> ATmega328P · C · No external libraries

## Project Goal
Turn-based Pokémon battle game on a microcontroller.
- Player selects attacks via joystick → confirmed with button
- 8×8 LED matrix shows HP bars + simple sprites + animations
- USART prints attack names, damage values, status text to terminal
- Enemy attacks back using pseudo-RNG
- Buzzer plays hit sounds and win/lose melody

---

## Hardware

| Pin/Interface | Module        | Role                          |
|---------------|---------------|-------------------------------|
| SPI (PB3/PB5/PB2) | MAX7219 + 8×8 LED Matrix | Display |
| ADC0 (PC0)    | Joystick X    | Select attack (left/right)    |
| INT0 (PD2)    | Button        | Confirm attack                |
| OC1A (PB1)    | Buzzer        | PWM tones & melodies          |
| USART0 (PD0/PD1) | USB→Serial | Terminal output (115200 baud) |

---

## File Structure

```
pokebattle/
├── main.c          # Game loop, state machine
├── matrix.c/.h     # MAX7219 SPI driver + frame renderer
├── game.c/.h       # Battle logic, HP, damage, RNG, enemy AI
├── input.c/.h      # ADC joystick + INT0 button debounce
├── sound.c/.h      # Buzzer PWM tones + melodies
├── uart.c/.h       # USART init + printf-style output
└── Makefile        # avr-gcc, atmega328p, 16MHz
```

---

## Modules to Implement

### `uart.c` — implement first, needed for all debugging
- `uart_init(115200)` — set UBRR, enable TX/RX
- `uart_print(const char *s)` — blocking transmit string
- `uart_println(const char *s)` — with `\r\n`
- `uart_print_int(int16_t n)` — print number as string

### `matrix.c` — core display driver
- `matrix_init()` — SPI bitbang init (MOSI=PB3, SCK=PB5, CS=PB2)
- `matrix_send(uint8_t reg, uint8_t data)` — send one MAX7219 register
- `matrix_setup()` — configure MAX7219 (decode off, intensity, scan limit, normal op)
- `matrix_clear()` — all LEDs off
- `matrix_set_row(uint8_t row, uint8_t bitmask)` — set one row
- `matrix_render(uint8_t frame[8])` — push full 8-byte frame to matrix
- `matrix_blink(uint8_t row, uint8_t times)` — blink a row N times (hit animation)

### `input.c` — joystick + button
- `adc_init()` — ADMUX/ADCSRA setup, AVcc reference
- `adc_read(uint8_t channel)` — blocking single conversion, returns 0–1023
- `joystick_direction()` — returns `LEFT`, `RIGHT`, or `CENTER` based on ADC0 threshold
- `button_init()` — INT0 falling edge interrupt, enable pull-up on PD2
- `button_pressed()` — returns 1 if flag set since last call, clears flag

### `sound.c` — buzzer via Timer1 PWM
- `sound_init()` — Timer1 Fast PWM, OC1A output (PB1)
- `sound_tone(uint16_t freq_hz, uint16_t duration_ms)` — play blocking tone
- `sound_hit()` — short high beep (attack lands)
- `sound_win()` — ascending melody (3–4 notes)
- `sound_lose()` — descending melody (3–4 notes)
- `sound_select()` — short click on cursor move

### `game.c` — battle logic
```c
typedef struct {
    int8_t hp;        // current HP (max 8, maps to 8 LEDs)
    int8_t max_hp;
} Fighter;

typedef struct {
    const char *name;
    int8_t damage;    // base damage
} Attack;
```
- `game_init()` — set player/enemy HP to 8, define attack table
- `game_player_attack(uint8_t attack_idx)` — subtract damage from enemy, uart log
- `game_enemy_attack()` — pick random attack via RNG, subtract from player, uart log
- `game_rng()` — return pseudo-random uint8 using TCNT1 as seed
- `game_is_over()` — returns `WIN`, `LOSE`, or `ONGOING`

### `main.c` — state machine
```
States: IDLE → SELECT_ATTACK → CONFIRM → PLAYER_ATTACKS →
        ENEMY_ATTACKS → CHECK_RESULT → GAME_OVER → IDLE
```
- On `SELECT_ATTACK`: poll joystick, update cursor LED on matrix row 7, play select sound
- On `CONFIRM`: button ISR sets flag → transition to `PLAYER_ATTACKS`
- On `PLAYER_ATTACKS`: call `game_player_attack()`, update enemy HP bar, blink animation
- On `ENEMY_ATTACKS`: `_delay_ms(600)`, call `game_enemy_attack()`, update player HP bar
- On `GAME_OVER`: play win/lose melody, uart print result, wait 3s, reset

---

## Matrix Layout

```
Row 0  ████████  ← Enemy HP bar  (8 = full, 0 = dead)
Row 1  ········  ← (empty / enemy name blink)
Row 2  ·██·██··  ← Enemy sprite  (static bitmask)
Row 3  ··████··  ←
Row 4  ··████··  ← Player sprite (static bitmask)
Row 5  ·██·██··  ←
Row 6  ········  ← (empty / cursor row)
Row 7  █·······  ← Attack cursor (bit position = selected attack index)
```

HP bar value: `hp_to_bitmask(int8_t hp)` → `(0xFF << (8 - hp)) & 0xFF`

---

## Attack Table (example)
```c
Attack attacks[] = {
    { "TACKLE",       10 },
    { "THUNDERSHOCK", 25 },
    { "QUICK ATTACK", 15 },
};
// 3 attacks → cursor has 3 positions on row 7: bit 0, bit 3, bit 6
```

---

## USART Output Format
```
=== POKEBATTLE START ===
Your HP: 8 | Enemy HP: 8

> You use THUNDERSHOCK! (25 dmg)
  Enemy HP: 3

> Enemy uses TACKLE! (10 dmg)
  Your HP: 6

...

*** YOU WIN! ***
```

---

## Constraints
- Language: C only (no C++)
- Allowed headers: `<avr/io.h>`, `<avr/interrupt.h>`, `<util/delay.h>`, `<stdint.h>`, `<string.h>`
- No external libraries (no Arduino, no LCD lib, no SPI lib)
- Clock: 16 MHz, set F_CPU accordingly
- Compiler: avr-gcc, target atmega328p

---

## Build
```makefile
MCU     = atmega328p
F_CPU   = 16000000UL
CC      = avr-gcc
CFLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall

flash:
    avrdude -p m328p -c usbasp -U flash:w:main.hex
```

---

## Implementation Order
1. `uart.c` — get terminal output working first
2. `matrix.c` — get one LED row lighting up
3. `input.c` — joystick ADC + button ISR
4. `game.c` — battle logic, test via USART only
5. `sound.c` — add tones last
6. `main.c` — wire everything into state machine
