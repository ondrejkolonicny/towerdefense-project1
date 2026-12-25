
#include "map.h"
#include "tower.h"
#include "enemy.h"
#include "render.h"

#include "definitions.h"

void draw_map(Tile map[ROWS][COLS], GameWindow specs)
{

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++) // musi se pak na konci predelat na textury, asi funkce na prirazeni jednotlivych textur jeste do tehle
        {
            if (map[i][j].type == TYPE_GRASS)
            {
                SDL_SetRenderDrawColor(specs.renderer, 0, 255, 0, 255);
                fill_tile(i, j, specs);
            }
            else if (map[i][j].type == TYPE_PATH)
            {
                SDL_SetRenderDrawColor(specs.renderer, 255, 255, 0, 255);
                fill_tile(i, j, specs);
            }
            else if (map[i][j].type == TYPE_WATER)
            {
                SDL_SetRenderDrawColor(specs.renderer, 0, 0, 255, 255);
                fill_tile(i, j, specs);
            }
        }
    }
}

void fill_tile(int row, int col, GameWindow specs)
{
    int x = col * specs.tile_size_w;
    int y = row * specs.tile_size_h;

    int next_x = (col == COLS - 1) ? specs.window_w : (int)((col + 1) * specs.tile_size_w);
    int next_y = (row == ROWS - 1) ? specs.window_h : (int)((row + 1) * specs.tile_size_h);

    SDL_Rect current_tile = {
        .x = x,
        .y = y,
        .w = next_x - x,
        .h = next_y - y};

    SDL_RenderFillRect(specs.renderer, &current_tile);
}

void draw_btn(SDL_Point btn, GameWindow specs)
{

    SDL_Rect tile = {
        .x = btn.x * specs.tile_size_w,
        .y = btn.y * specs.tile_size_h,
        .w = specs.tile_size_w,
        .h = specs.tile_size_h};

    SDL_SetRenderDrawColor(specs.renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(specs.renderer, &tile);
}

void draw_towers(TowerState t_state, GameWindow specs)
{
    for (int i = 0; i < t_state.tower_count; i++)
    {
        float x = t_state.towers[i].x * specs.tile_size_w;
        float y = t_state.towers[i].y * specs.tile_size_h;
        int w = 10;
        int h = 10;

        SDL_Rect current_tower = {
            .x = x - 0.5 * w,
            .y = y - 0.5 * h,
            .w = w,
            .h = h};

        SDL_SetRenderDrawColor(specs.renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(specs.renderer, &current_tower);
    }
}

void draw_enemies(EnemyStruct e_struct, GameWindow specs)
{
    for (int i = 0; i < e_struct.enemy_count; i++)
    {
        if (!e_struct.enemies[i].is_active)
        {
            continue;
        }

        float x = e_struct.enemies[i].x * specs.tile_size_w;
        float y = e_struct.enemies[i].y * specs.tile_size_h;
        int w = specs.tile_size_w / 4;
        int h = specs.tile_size_h / 4;

        SDL_Rect current_enemy = {
            .x = x - 0.5 * w,
            .y = y - 0.5 * h,
            .w = w,
            .h = h};

        SDL_SetRenderDrawColor(specs.renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(specs.renderer, &current_enemy);
    }
}

void draw_projectiles(TowerState t_struct, EnemyStruct e_struct, GameWindow specs)
{
    for (int i = 0; i < t_struct.tower_count; i++)
    {
        if (t_struct.towers[i].enemy_index == -1)
        {
            continue;
        }

        int e_index = t_struct.towers[i].enemy_index;
        SDL_SetRenderDrawColor(specs.renderer, 255, 0, 0, 255);
        SDL_RenderDrawLine(
            specs.renderer,
            t_struct.towers[i].x * specs.tile_size_w,
            t_struct.towers[i].y * specs.tile_size_h,
            e_struct.enemies[e_index].x * specs.tile_size_w,
            e_struct.enemies[e_index].y * specs.tile_size_h);
    }
}