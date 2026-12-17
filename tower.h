#ifndef TOWER_H
#define TOWER_H

#include "definitions.h"
#include "map.h"

typedef enum
{
    TYPE_NORMAL,
    TYPE_RANGE,
    TYPE_SLOW

} TowerType;

typedef struct
{
    int x;
    int y;
    int size;
    int radius;
    int attack_rate;
    int cost;
    TowerType type;

} Tower;

typedef struct
{
    SDL_Rect rect;
    bool is_placing_tower;
    TowerType type;

} TowerBtnRect;

void update_tower_btn_rect(TowerBtnRect *tower_btn, float tile_size_w, float tile_size_h);
void init_tower_btn(TowerBtnRect *tower_btn, float tile_size_w, float tile_size_h);

void place_tower(SDL_Point mouse_tile, Tile map[ROWS][COLS], Tower towers[ROWS * COLS], int tower_count);
void add_tower_to_towers(SDL_Point mouse_tile, Tower towers[ROWS * COLS], int tower_count);
void add_type_to_btn(SDL_Point mouse_tile, TowerBtnRect *tower_button);
void add_values_to_tower(Tower towers[ROWS * COLS], TowerBtnRect tower_button, int tower_count);
void draw_towers(Tower towers[ROWS * COLS], int tower_count, SDL_Renderer *renderer, float tile_size_w, float tile_size_h);
void draw_tower_projectiles();

#endif