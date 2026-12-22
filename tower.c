#include "tower.h"

#include "definitions.h"
#include "map.h"
#include "enemy.h"
#include <stdbool.h>

const TowerStats TOWER_STATS[TOWER_TYPE_COUNT] = {
    [TOWER_BASIC] = {.cost = 100, .radius = 4, .attack_rate = 4},
    [TOWER_RANGE] = {.cost = 200, .radius = 7, .attack_rate = 2},
    [TOWER_SLOW] = {.cost = 250, .radius = 5, .attack_rate = 3}};

void init_tower_btn(TowerBtn *tower_btn)
{
    tower_btn->tile.x = COLS - 1;
    tower_btn->tile.y = ROWS - 1;
    tower_btn->is_choosing_tower = false;
    tower_btn->is_placing_tower = false;
}

void init_tower_choices(TowerChoice choices[TOWER_TYPE_COUNT])
{
    for (int i = 0; i < TOWER_TYPE_COUNT; i++)
    {
        choices[i].was_pressed = false;
        choices[i].tile.x = COLS - TOWER_TYPE_COUNT + i;
        choices[i].tile.y = ROWS - 1;
        choices[i].type = i;
    }
}

void place_tower(SDL_Point mouse_tile, Tile map[ROWS][COLS], Tower towers[ROWS * COLS], int tower_count)
{
    map[mouse_tile.y][mouse_tile.x].has_tower = true;
    add_tower_to_towers(mouse_tile, towers, tower_count);
}

void add_tower_to_towers(SDL_Point mouse_tile, Tower towers[ROWS * COLS], int tower_count)
{
    towers[tower_count].x = mouse_tile.x + 0.5;
    towers[tower_count].y = mouse_tile.y + 0.5;
}

void add_values_to_tower(Tower towers[ROWS * COLS], TowerChoice choices[TOWER_TYPE_COUNT], int tower_count)
{
    for (int i = 0; i < TOWER_TYPE_COUNT; i++)
    {
        if (choices[i].was_pressed)
        {
            int type = choices[i].type;
            towers[tower_count].type = type;
            towers[tower_count].cost = TOWER_STATS[type].cost;
            towers[tower_count].radius = TOWER_STATS[type].radius;
            towers[tower_count].attack_rate = TOWER_STATS[type].attack_rate;

            choices[i].was_pressed = false;
        }
    }
}