#include "tower.h"

#include "definitions.h"
#include "map.h"
#include <stdbool.h>

void update_tower_btn_rect(TowerBtnRect *tower_btn, float tile_size_w, float tile_size_h)
{
    tower_btn->rect.x = (COLS - AMOUNT_OF_TOWER_TYPES) * tile_size_w;
    tower_btn->rect.y = (ROWS - 1) * tile_size_h;
    tower_btn->rect.w = AMOUNT_OF_TOWER_TYPES * tile_size_w;
    tower_btn->rect.h = tile_size_h;
}

void init_tower_btn(TowerBtnRect *tower_btn, float tile_size_w, float tile_size_h)
{
    update_tower_btn_rect(tower_btn, tile_size_w, tile_size_h);
    tower_btn->is_placing_tower = false;
}

// if placable == true turns off placing tower button and then changes the pressed tile value of has tower to true
void place_tower(SDL_Point mouse_tile, Tile map[ROWS][COLS], Tower towers[ROWS * COLS], int tower_count)
{

    map[mouse_tile.y][mouse_tile.x].has_tower = true;
    add_tower_to_towers(mouse_tile, towers, tower_count);
}

// adds tower to towers and sets its values
void add_tower_to_towers(SDL_Point mouse_tile, Tower towers[ROWS * COLS], int tower_count)
{
    towers[tower_count].x = mouse_tile.x;
    towers[tower_count].y = mouse_tile.y;
}

// adds towerType to the button
void add_type_to_btn(SDL_Point mouse_tile, TowerBtnRect *tower_button)
{
    if (mouse_tile.x == COLS - 1)
        tower_button->type = TYPE_NORMAL;

    else if (mouse_tile.x == COLS - 2)
        tower_button->type = TYPE_RANGE;

    else if (mouse_tile.x == COLS - 3)
        tower_button->type = TYPE_SLOW;
}

// adds values to current tower from the button
void add_values_to_tower(Tower towers[ROWS * COLS], TowerBtnRect tower_button, int tower_count)
{
    if (tower_button.type == TYPE_NORMAL)
    {
        towers[tower_count].type = TYPE_NORMAL;
        towers[tower_count].cost = 100;
        towers[tower_count].radius = 3;
        towers[tower_count].attack_rate = 5;
    }

    else if (tower_button.type == TYPE_RANGE)
    {
        towers[tower_count].type = TYPE_RANGE;
        towers[tower_count].cost = 250;
        towers[tower_count].radius = 5;
        towers[tower_count].attack_rate = 2;
    }

    else if (tower_button.type == TYPE_SLOW)
    {
        towers[tower_count].type = TYPE_SLOW;
        towers[tower_count].cost = 175;
        towers[tower_count].radius = 3;
        towers[tower_count].attack_rate = 3;
    }
}

void draw_towers(Tower towers[ROWS * COLS], int tower_count, SDL_Renderer *renderer, float tile_size_w, float tile_size_h)
{
    for (int i = 0; i < tower_count; i++)
    {
        int x = towers[i].x * tile_size_w + tile_size_w / 2;
        int y = towers[i].y * tile_size_h + tile_size_h / 2;

        int w = 10;
        int h = 10;

        SDL_Rect current_tower =
            {
                .x = x - 0.5 * w,
                .y = y - 0.5 * h,
                .w = w,
                .h = h};

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(renderer, &current_tower);
    }
}