#include <SDL.h>
#include <stdio.h>
#include <stdbool.h>

#include "definitions.h"
#include "map.h"
#include "tower.h"
#include "enemy.h"
#include "render.h"

bool are_points_equal(SDL_Point a, SDL_Point b);

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    int window_w = 800;
    int window_h = 600;
    float tile_size_w = 40;
    float tile_size_h = 40;

    SDL_Window *window = SDL_CreateWindow(
        "main window", // title
        100,
        100,
        window_w,
        window_h,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    Tile map[ROWS][COLS] = {0};
    init_map(map);
    Tower towers[ROWS * COLS] = {0};
    int tower_count = 0;
    TowerBtn tower_button;
    init_tower_btn(&tower_button);
    TowerChoice tower_choices[AMOUNT_OF_TOWER_TYPES] = {0}; // tady to ted resim
    init_tower_choices(tower_choices);
    Enemy enemies[MAX_ENEMIES] = {0};
    int enemy_count = 0;
    WaveBtn wave_button;
    init_wave_btn(&wave_button);
    int wave_counter = 0;

    Uint64 last = SDL_GetPerformanceCounter();
    Uint64 now;

    SDL_Event event = {};
    int running = 1;
    while (running == 1)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = 0;
            }
            else if (event.type == SDL_MOUSEBUTTONUP)
            {
                SDL_Point mouse_coords = {
                    .x = event.button.x,
                    .y = event.button.y,
                };
                SDL_Point mouse_tile = {
                    .x = (int)(mouse_coords.x / tile_size_w),
                    .y = (int)(mouse_coords.y / tile_size_h),
                };

                if (tower_button.is_choosing_tower)
                {
                    for (int i = 0; i < AMOUNT_OF_TOWER_TYPES; i++)
                    {
                        if (are_points_equal(mouse_tile, tower_choices[i].tile))
                        {
                            tower_button.is_placing_tower = true;
                            tower_choices[i].was_pressed = true;
                        }
                    }

                    tower_button.is_choosing_tower = false;
                }
                else if (tower_button.is_placing_tower)
                {
                    if (map[mouse_tile.y][mouse_tile.x].is_buildable && !map[mouse_tile.y][mouse_tile.x].has_tower)
                    {
                        place_tower(mouse_tile, map, towers, tower_count);
                        add_values_to_tower(towers, tower_choices, tower_count);
                        tower_count++;
                        tower_button.is_placing_tower = false;
                    }
                }
                else if (are_points_equal(mouse_tile, wave_button.tile) && !wave_button.is_wave_active && !tower_button.is_choosing_tower)
                {
                    wave_button.is_wave_active = true;
                    start_wave(wave_counter, enemies, &enemy_count);
                }
                else if (are_points_equal(mouse_tile, tower_button.tile) && !tower_button.is_choosing_tower)
                {
                    tower_button.is_choosing_tower = true;
                }

                printf("choosing towr active? :%d\nplacing twr active: %d\n", tower_button.is_choosing_tower, tower_button.is_placing_tower);
                printf("wave active? : %d\n", wave_button.is_wave_active);
                printf("tower count : %d\n", tower_count);
                printf("first tower : (%d, %d) type: %d\n\n", towers[0].x, towers[0].y, towers[0].type);
            }
            else if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                {
                    SDL_GetWindowSize(window, &window_w, &window_h);
                    tile_size_w = (float)window_w / COLS;
                    tile_size_h = (float)window_h / ROWS;
                }
            }
        }

        now = SDL_GetPerformanceCounter();
        double delta_time = (now - last) / (double)SDL_GetPerformanceFrequency();
        last = now;
        if (delta_time > 0.05)
        {
            delta_time = 0.05;
        }

        if (enemy_count > 0)
        {
            move_enemies(enemies, &enemy_count, delta_time, &wave_button);
        }

        SDL_RenderClear(renderer);
        draw_map(renderer, map, tile_size_w, tile_size_h, window_w, window_h);
        draw_btn(renderer, wave_button.tile, tile_size_w, tile_size_h);
        draw_enemies(renderer, enemies, enemy_count, tile_size_h, tile_size_h);
        draw_towers(renderer, towers, tower_count, tile_size_w, tile_size_h);
        if (!tower_button.is_choosing_tower)
        {
            draw_btn(renderer, tower_button.tile, tile_size_w, tile_size_h);
        }
        else
        {
            for (int i = 0; i < AMOUNT_OF_TOWER_TYPES; i++)
            {
                SDL_Point tile = {
                    .x = tower_choices[i].tile.x,
                    .y = tower_choices[i].tile.y};

                draw_btn(renderer, tile, tile_size_w, tile_size_h);
            }
        }

        // double buffering
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

bool are_points_equal(SDL_Point a, SDL_Point b)
{
    return a.x == b.x && a.y == b.y;
}
