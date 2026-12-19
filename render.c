
#include "map.h"
#include "tower.h"
#include "enemy.h"
#include "render.h"

#include "definitions.h"

void draw_map(SDL_Renderer *renderer, Tile map[ROWS][COLS], float tile_size_width, float tile_size_height, int window_width, int window_height)
{

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++) // musi se pak na konci predelat na textury, asi funkce na prirazeni jednotlivych textur jeste do tehle
        {
            if (map[i][j].type == TYPE_GRASS)
            {
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }
            else if (map[i][j].type == TYPE_PATH)
            {
                SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }
            else if (map[i][j].type == TYPE_WATER)
            {
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }
        }
    }
}

void fill_tile(SDL_Renderer *renderer, int row, int col, float tile_size_width, float tile_size_height, int window_width, int window_height)
{
    int x = col * tile_size_width;
    int y = row * tile_size_height;

    int next_x = (col == COLS - 1) ? window_width : (int)((col + 1) * tile_size_width);
    int next_y = (row == ROWS - 1) ? window_height : (int)((row + 1) * tile_size_height);

    SDL_Rect current_tile = {
        .x = x,
        .y = y,
        .w = next_x - x,
        .h = next_y - y};

    SDL_RenderFillRect(renderer, &current_tile);
}

void draw_btn(SDL_Renderer *renderer, SDL_Point btn, float tile_size_w, float tile_size_h)
{
    SDL_Rect tile =
        {
            .x = btn.x * tile_size_w,
            .y = btn.y * tile_size_h,
            .w = tile_size_w,
            .h = tile_size_h};

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(renderer, &tile);
}

void draw_towers(SDL_Renderer *renderer, Tower towers[ROWS * COLS], int tower_count, float tile_size_w, float tile_size_h)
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

void draw_enemies(SDL_Renderer *renderer, Enemy enemies[MAX_ENEMIES], int enemy_count, float tile_size_w, float tile_size_h)
{
    for (int i = 0; i < enemy_count; i++)
    {
        if (!enemies[i].is_active)
        {
            continue;
        }

        int x = enemies[i].x * tile_size_w;
        int y = enemies[i].y * tile_size_h;
        int w = 10;
        int h = 10;

        SDL_Rect current_enemy =
            {
                .x = x - 0.5 * w,
                .y = y - 0.5 * h,
                .w = w,
                .h = h};

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(renderer, &current_enemy);
    }
}