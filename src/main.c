#include "uart.h"
#include "matrix.h"
#include "input.h"
#include "game.h"
#include <avr/interrupt.h>
#include <util/delay.h>

#define CURSOR_POS(c)  ((uint8_t[]){0x01, 0x08, 0x40})[c]
#define HP_BAR(hp)     ((uint8_t)((0xFF << (8 - (hp))) & 0xFF))

static const uint8_t enemy_sprite[2] = { 0x66, 0x3C };
static const uint8_t player_sprite[2] = { 0x3C, 0x66 };

enum { IDLE, SELECT_ATTACK, CONFIRM, PLAYER_ATTACKS, ENEMY_ATTACKS, CHECK_RESULT, GAME_OVER };

static void render_frame(uint8_t cursor, int8_t player_hp, int8_t enemy_hp)
{
    uint8_t frame[8];
    frame[0] = HP_BAR(enemy_hp);
    frame[1] = 0x00;
    frame[2] = enemy_sprite[0];
    frame[3] = enemy_sprite[1];
    frame[4] = player_sprite[0];
    frame[5] = player_sprite[1];
    frame[6] = 0x00;
    frame[7] = CURSOR_POS(cursor);
    matrix_render(frame);
}

int main(void)
{
    uint8_t state = IDLE;
    uint8_t cursor = 0;
    uint8_t quit = 0;

    uart_init(115200);
    matrix_init();
    matrix_setup();
    adc_init();
    button_init();

    game_init();
    render_frame(cursor, player.hp, enemy.hp);

    while (1)
    {
        switch (state)
        {
        case IDLE:
            if (button_pressed())
            {
                state = SELECT_ATTACK;
                cursor = 0;
                render_frame(cursor, player.hp, enemy.hp);
            }
            break;

        case SELECT_ATTACK:
        {
            uint8_t dir = joystick_direction();
            if (dir == LEFT && cursor > 0)
            {
                cursor--;
                render_frame(cursor, player.hp, enemy.hp);
                _delay_ms(200);
            }
            else if (dir == RIGHT && cursor < 2)
            {
                cursor++;
                render_frame(cursor, player.hp, enemy.hp);
                _delay_ms(200);
            }

            if (button_pressed())
                state = CONFIRM;
            break;
        }

        case CONFIRM:
            if (game_is_over() != ONGOING)
                break;
            state = PLAYER_ATTACKS;
            break;

        case PLAYER_ATTACKS:
            game_player_attack(cursor);
            render_frame(cursor, player.hp, enemy.hp);
            matrix_blink(0, 3);
            state = ENEMY_ATTACKS;
            break;

        case ENEMY_ATTACKS:
            _delay_ms(600);
            game_enemy_attack();
            render_frame(cursor, player.hp, enemy.hp);
            matrix_blink(4, 3);
            state = CHECK_RESULT;
            break;

        case CHECK_RESULT:
            if (game_is_over() == WIN)
            {
                uart_println("*** YOU WIN! ***");
                state = GAME_OVER;
            }
            else if (game_is_over() == LOSE)
            {
                uart_println("*** YOU LOSE! ***");
                state = GAME_OVER;
            }
            else
            {
                state = SELECT_ATTACK;
            }
            break;

        case GAME_OVER:
            _delay_ms(3000);
            game_init();
            cursor = 0;
            render_frame(cursor, player.hp, enemy.hp);
            state = IDLE;
            break;
        }
    }
}