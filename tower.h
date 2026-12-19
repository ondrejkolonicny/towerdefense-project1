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
    int radius;
    int attack_rate;
    int cost;
    TowerType type;
} Tower;

typedef struct
{
    SDL_Point tile;
    bool is_choosing_tower;
    bool is_placing_tower;
} TowerBtn;

typedef struct
{
    SDL_Point tile;
    TowerType type;
    bool was_pressed;
} TowerChoice;

void init_tower_btn(TowerBtn *tower_btn);
void init_tower_choices(TowerChoice choices[AMOUNT_OF_TOWER_TYPES]);

void place_tower(SDL_Point mouse_tile, Tile map[ROWS][COLS], Tower towers[ROWS * COLS], int tower_count);
void add_tower_to_towers(SDL_Point mouse_tile, Tower towers[ROWS * COLS], int tower_count);
void add_values_to_tower(Tower towers[ROWS * COLS], TowerChoice choices[AMOUNT_OF_TOWER_TYPES], int tower_count);

#endif