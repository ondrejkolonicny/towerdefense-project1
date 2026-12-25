#ifndef RENDER_H
#define RENDER_H

#include "definitions.h"

void draw_map(Tile map[ROWS][COLS], GameWindow specs);
void fill_tile(int row, int col, GameWindow specs);
void draw_btn(SDL_Point btn, GameWindow specs);
void draw_towers(TowerState t_state, GameWindow specs);
void draw_enemies(EnemyStruct e_struct, GameWindow specs);
void draw_projectiles(TowerState t_struct, EnemyStruct e_struct, GameWindow specs);

#endif