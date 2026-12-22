#ifndef TOWER_H
#define TOWER_H

#include "definitions.h"
#include "map.h"
#include "enemy.h"

#define TOWER_TYPE_COUNT 3

typedef struct
{
    int radius;
    int attack_rate;
    int cost;
} TowerStats;

typedef enum
{
    TOWER_BASIC,
    TOWER_RANGE,
    TOWER_SLOW
} TowerType;

typedef struct
{
    float x;
    float y;
    int radius;
    int attack_rate;
    float shoot_timer;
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
void init_tower_choices(TowerChoice choices[TOWER_TYPE_COUNT]);

void place_tower(SDL_Point mouse_tile, Tile map[ROWS][COLS], Tower towers[ROWS * COLS], int tower_count);
void add_tower_to_towers(SDL_Point mouse_tile, Tower towers[ROWS * COLS], int tower_count);
void add_values_to_tower(Tower towers[ROWS * COLS], TowerChoice choices[TOWER_TYPE_COUNT], int tower_count);

#endif