#ifndef MAP_H
#define MAP_H

#include "definitions.h"

void init_map(Tile map[ROWS][COLS]);
void draw_map(SDL_Renderer *renderer, Tile map[ROWS][COLS], float tile_size_width, float tile_size_height, int window_width, int window_height);
void fill_tile(SDL_Renderer *renderer, int row, int col, float tile_size_width, float tile_size_height, int window_width, int window_height);

#endif