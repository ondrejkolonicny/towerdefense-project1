#include "tower.h"

const TowerStats TOWER_STATS[TOWER_TYPE_COUNT] = {
    [TOWER_BASIC] = {.cost = 100, .radius = 4, .attack_damage = 90},
    [TOWER_RANGE] = {.cost = 200, .radius = 7, .attack_damage = 70},
    [TOWER_SLOW] = {.cost = 250, .radius = 5, .attack_damage = 60}};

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

void place_tower(TowerState *t_state, SDL_Point mouse_tile, Tile map[ROWS][COLS])
{
    map[mouse_tile.y][mouse_tile.x].has_tower = true;
    add_tower_to_towers(t_state, mouse_tile);
}

void add_tower_to_towers(TowerState *t_state, SDL_Point mouse_tile)
{
    t_state->towers[t_state->tower_count].x = mouse_tile.x + 0.5;
    t_state->towers[t_state->tower_count].y = mouse_tile.y + 0.5;
    t_state->towers[t_state->tower_count].enemy_index = -1;
}

void add_values_to_tower(TowerState *t_state, TowerChoice choices[TOWER_TYPE_COUNT])
{
    for (int i = 0; i < TOWER_TYPE_COUNT; i++)
    {
        if (choices[i].was_pressed)
        {
            int type = choices[i].type;
            t_state->towers[t_state->tower_count].type = type;
            t_state->towers[t_state->tower_count].cost = TOWER_STATS[type].cost;
            t_state->towers[t_state->tower_count].radius = TOWER_STATS[type].radius;
            t_state->towers[t_state->tower_count].attack_damage = TOWER_STATS[type].attack_damage;

            choices[i].was_pressed = false;
        }
    }
}