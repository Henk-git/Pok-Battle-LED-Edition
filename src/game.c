#include "game.h"
#include "uart.h"
#include <avr/io.h>

Fighter player;
Fighter enemy;
Attack attacks[3] = {
    { "TACKLE",       10 },
    { "THUNDERSHOCK", 25 },
    { "QUICK ATTACK", 15 },
};

static uint8_t rng_state;

void game_init(void)
{
    player.hp = 8;
    player.max_hp = 8;
    enemy.hp = 8;
    enemy.max_hp = 8;
    rng_state = 0;

    TCCR1B |= (1 << CS10);          /* Timer 1, no prescaler */

    uart_println("=== POKEBATTLE START ===");
    uart_print("Your HP: ");
    uart_print_int(player.hp);
    uart_print(" | Enemy HP: ");
    uart_print_int(enemy.hp);
    uart_println("");
}

uint8_t game_rng(void)
{
    if (rng_state == 0)
        rng_state = TCNT1L;
    rng_state = (rng_state * 131) + 57;
    return rng_state;
}

void game_player_attack(uint8_t attack_idx)
{
    Attack *a = &attacks[attack_idx];
    enemy.hp -= a->damage;
    if (enemy.hp < 0) enemy.hp = 0;

    uart_print("> You use ");
    uart_print(a->name);
    uart_print("! (");
    uart_print_int(a->damage);
    uart_print(" dmg)");
    uart_println("");
    uart_print("  Enemy HP: ");
    uart_print_int(enemy.hp);
    uart_println("");
}

void game_enemy_attack(void)
{
    uint8_t idx = game_rng() % 3;
    Attack *a = &attacks[idx];
    player.hp -= a->damage;
    if (player.hp < 0) player.hp = 0;

    uart_print("> Enemy uses ");
    uart_print(a->name);
    uart_print("! (");
    uart_print_int(a->damage);
    uart_print(" dmg)");
    uart_println("");
    uart_print("  Your HP: ");
    uart_print_int(player.hp);
    uart_println("");
}

uint8_t game_is_over(void)
{
    if (enemy.hp <= 0) return WIN;
    if (player.hp <= 0) return LOSE;
    return ONGOING;
}