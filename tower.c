#include "tower.h"

#include "definitions.h"
#include "map.h"
#include <stdbool.h>

void init_tower_btn(TowerBtn *tower_btn)
{
    tower_btn->tile.x = COLS - 1;
    tower_btn->tile.y = ROWS - 1;
    tower_btn->is_choosing_tower = false;
}

void init_tower_choices(TowerChoice choices[AMOUNT_OF_TOWER_TYPES])
{
    for (int i = 0; i < AMOUNT_OF_TOWER_TYPES; i++)
    {
        choices[i].was_pressed = false;
        choices[i].tile.x = COLS - AMOUNT_OF_TOWER_TYPES + i;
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
    towers[tower_count].x = mouse_tile.x;
    towers[tower_count].y = mouse_tile.y;
}

void add_values_to_tower(Tower towers[ROWS * COLS], TowerChoice choices[AMOUNT_OF_TOWER_TYPES], int tower_count)
{
    for (int i = 0; i < AMOUNT_OF_TOWER_TYPES; i++)
    {
        if (choices[i].was_pressed)
        {
            if (choices[i].type == TYPE_NORMAL)
            {
                towers[tower_count].type = TYPE_NORMAL;
                towers[tower_count].cost = 100;
                towers[tower_count].radius = 3;
                towers[tower_count].attack_rate = 5;
            }

            else if (choices[i].type == TYPE_RANGE)
            {
                towers[tower_count].type = TYPE_RANGE;
                towers[tower_count].cost = 250;
                towers[tower_count].radius = 5;
                towers[tower_count].attack_rate = 2;
            }

            else if (choices[i].type == TYPE_SLOW)
            {
                towers[tower_count].type = TYPE_SLOW;
                towers[tower_count].cost = 175;
                towers[tower_count].radius = 3;
                towers[tower_count].attack_rate = 3;
            }
        }

        choices[i].was_pressed = false;
    }
}