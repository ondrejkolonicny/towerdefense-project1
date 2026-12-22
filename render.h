#ifndef RENDER_H
#define RENDER_H

#include "definitions.h"

void draw_map(Tile map[ROWS][COLS], GameWindow specs);
void fill_tile(int row, int col, GameWindow specs);
void draw_btn(SDL_Point btn, GameWindow specs);
void draw_towers(Tower towers[ROWS * COLS], int tower_count, GameWindow specs);
void draw_tower_projectiles();
void draw_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, GameWindow specs);

#endif