#ifndef TOWER_H
#define TOWER_H

#include "definitions.h"
#include "map.h"
#include <stdbool.h>

#define TOWER_TYPE_COUNT 3

typedef struct
{
    int radius;
    int attack_damage;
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
    int attack_damage;
    int attack_speed;
    float shoot_timer;
    int enemy_index;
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

typedef struct
{
    Tower towers[ROWS * COLS];
    int tower_count;
} TowerState;

void init_tower_btn(TowerBtn *tower_btn);
void init_tower_choices(TowerChoice choices[TOWER_TYPE_COUNT]);

void place_tower(TowerState *t_state, SDL_Point mouse_tile, Tile map[ROWS][COLS]);
void add_tower_to_towers(TowerState *t_state, SDL_Point mouse_tile);
void add_values_to_tower(TowerState *t_state, TowerChoice choices[TOWER_TYPE_COUNT]);

#endif