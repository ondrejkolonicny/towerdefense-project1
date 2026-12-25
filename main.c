#include <SDL.h>
#include <stdio.h>
#include <stdbool.h>

#include "definitions.h"
#include "map.h"
#include "tower.h"
#include "enemy.h"
#include "render.h"
#include "functions.h"
#include "projectile.h"

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    GameWindow window_specs = {
        .window_w = STARTING_W,
        .window_h = STARTING_H,
        .tile_size_w = STARTING_W / COLS,
        .tile_size_h = STARTING_H / ROWS};

    SDL_Window *window = SDL_CreateWindow(
        "main window", // title
        100,
        100,
        window_specs.window_w,
        window_specs.window_h,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    window_specs.renderer = renderer;

    Uint64 last = SDL_GetPerformanceCounter();
    Uint64 now;

    Tile map[ROWS][COLS] = {0};
    init_map(map);

    PlayerState player = {
        .player_health = 100,
        .player_money = 150};

    TowerBtn tower_button;
    init_tower_btn(&tower_button);
    TowerChoice tower_choices[TOWER_TYPE_COUNT] = {0};
    init_tower_choices(tower_choices);

    TowerState tower_state = {0};

    WaveBtn wave_button;
    init_wave_btn(&wave_button);

    WaveState wave = {0};

    SDL_Event event = {0};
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
                    .x = (int)(mouse_coords.x / window_specs.tile_size_w),
                    .y = (int)(mouse_coords.y / window_specs.tile_size_h),
                };

                if (mouse_tile.x > COLS || mouse_tile.y > ROWS || mouse_tile.x < 0 || mouse_tile.y < 0)
                {
                    printf("\nout of bounds\n");
                    continue;
                }

                if (tower_button.is_choosing_tower)
                {
                    for (int i = 0; i < TOWER_TYPE_COUNT; i++)
                    {
                        if (are_points_equal(mouse_tile, tower_choices[i].tile) && player.player_money >= 5)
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
                        place_tower(&tower_state, mouse_tile, map);
                        add_values_to_tower(&tower_state, tower_choices);
                        tower_state.tower_count++;
                        tower_button.is_placing_tower = false;
                    }
                }
                else if (are_points_equal(mouse_tile, wave_button.tile) && !wave.is_wave_active)
                {
                    wave.is_wave_active = true;
                    start_wave(&wave);
                }
                else if (are_points_equal(mouse_tile, tower_button.tile))
                {
                    tower_button.is_choosing_tower = true;
                }

                printf("\nchoosing towr active? :%d\nplacing twr active: %d\n", tower_button.is_choosing_tower, tower_button.is_placing_tower);
                printf("wave active? : %d\n", wave.is_wave_active);
                printf("tower count : %d\n", tower_state.tower_count);
                printf("first tower : (%f, %f) type: %d\n", tower_state.towers[0].x, tower_state.towers[0].y, tower_state.towers[0].type);
                printf("mouse x: %d y: %d\n", mouse_tile.x, mouse_tile.y);
            }
            else if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                {
                    SDL_GetWindowSize(window, &window_specs.window_w, &window_specs.window_h);
                    window_specs.tile_size_w = (float)window_specs.window_w / COLS;
                    window_specs.tile_size_h = (float)window_specs.window_h / ROWS;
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

        if (wave.is_wave_active)
        {
            update_spawning(&wave, delta_time);
        }
        if (wave.enemy_group.enemy_count > 0)
        {
            move_enemies(&wave, delta_time, &wave_button, &player);
            damage_enemies(tower_state, &wave.enemy_group, delta_time);
            disable_unhealthy(&tower_state, &wave.enemy_group);
        }

        printf("e_index: %d\n", tower_state.towers[0].enemy_index);

        SDL_RenderClear(renderer);
        draw_map(map, window_specs);
        draw_enemies(wave.enemy_group, window_specs); // enemy_group
        draw_btn(wave_button.tile, window_specs);
        draw_towers(tower_state, window_specs);
        if (wave.is_wave_active)
        {
            assign_enemy(&tower_state, &wave.enemy_group);
            draw_projectiles(tower_state, wave.enemy_group, window_specs);
        }
        if (!tower_button.is_choosing_tower)
        {
            draw_btn(tower_button.tile, window_specs);
        }
        else
        {
            for (int i = 0; i < TOWER_TYPE_COUNT; i++)
            {
                SDL_Point tile = {
                    .x = tower_choices[i].tile.x,
                    .y = tower_choices[i].tile.y};

                draw_btn(tile, window_specs);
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
