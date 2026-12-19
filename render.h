#ifndef RENDER_H
#define RENDER_H

#include "definitions.h"

void draw_map(SDL_Renderer *renderer, Tile map[ROWS][COLS], float tile_size_width, float tile_size_height, int window_width, int window_height);
void fill_tile(SDL_Renderer *renderer, int row, int col, float tile_size_width, float tile_size_height, int window_width, int window_height);
void draw_btn(SDL_Renderer *renderer, SDL_Point btn, float tile_size_w, float tile_size_h);
void draw_towers(SDL_Renderer *renderer, Tower towers[ROWS * COLS], int tower_count, float tile_size_w, float tile_size_h);
void draw_tower_projectiles();
void draw_enemies(SDL_Renderer *renderer, Enemy enemies[MAX_ENEMIES], int enemy_count, float tile_size_w, float tile_size_h);

#endif