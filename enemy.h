#ifndef ENEMY_H
#define ENEMY_H

#include "definitions.h"

void start_wave(int wave_counter, Enemy enemies[MAX_ENEMIES], int *enemy_count);
void create_enemy(Enemy enemies[MAX_ENEMIES], int *enemy_count);
void move_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, double deltaTime);
void draw_enemies();

#endif