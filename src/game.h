#ifndef GAME_H
#define GAME_H

#include <stdint.h>

// Spielstatus
#define ONGOING 0
#define WIN     1
#define LOSE    2

// Kampfteilnehmer mit Trefferpunkten
typedef struct {
    int8_t hp;
    int8_t max_hp;
} Fighter;

// Angriff mit Namen und Schaden
typedef struct {
    const char *name;
    int8_t damage;
} Attack;

void game_init(void);
void game_player_attack(uint8_t attack_idx);
void game_enemy_attack(void);
uint8_t game_rng(void);
uint8_t game_is_over(void);

extern Fighter player;
extern Fighter enemy;
extern Attack attacks[3];

#endif