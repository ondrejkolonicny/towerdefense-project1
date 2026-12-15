#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <stdio.h>
#include <stdbool.h>

#include "definitions.h"
#include "map.h"
#include "tower.h"
#include "enemy.h"

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    int window_width = 800;
    int window_height = 600;
    SDL_Window *window = SDL_CreateWindow(
        "main window", // title
        100,
        100,
        window_width,
        window_height,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE

    );
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC

    ); // accelrated pozuiva gpu vsync at to jede na 60fps

    float tile_size_width = 40;
    float tile_size_height = 40;

    TowerBtnRect tower_button = {
        .rect = {(COLS - AMOUNT_OF_TOWER_TYPES) * tile_size_width, (ROWS - 1) * tile_size_height, AMOUNT_OF_TOWER_TYPES * tile_size_width, tile_size_height},
        .is_placing_tower = false,
    };
    WaveBtn wave_button = {
        .tile = {(COLS - 1) * tile_size_width, 0, tile_size_width, tile_size_height},
        .is_wave_active = false,
    };

    Tile map[ROWS][COLS] = {0};
    init_map(map);

    Tower towers[ROWS * COLS] = {0};
    int tower_count = 0;

    Enemy enemies[MAX_ENEMIES] = {0};
    int enemy_count = 0;
    int wave_counter = 0;
    // pri kazde wavce se zapne nejaky active_wave a pricte to do wave_counter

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
                    .x = (int)mouse_coords.x / tile_size_width,  // columns
                    .y = (int)mouse_coords.y / tile_size_height, // rows
                };

                if (SDL_PointInRect(&mouse_coords, &tower_button.rect))
                {
                    tower_button.is_placing_tower = true;
                    add_type_to_btn(mouse_tile, &tower_button);

                    if (tower_button.type == TYPE_RANGE)
                    {
                        printf("type range\n");
                    }
                    else if (tower_button.type == TYPE_NORMAL)
                    {
                        printf("type normal\n");
                    }
                    else if (tower_button.type == TYPE_SLOW)
                    {
                        printf("type slow\n");
                    }
                }
                else if (tower_button.is_placing_tower)
                {
                    if (map[mouse_tile.y][mouse_tile.x].is_buildable && !map[mouse_tile.y][mouse_tile.x].has_tower)
                    {
                        place_tower(mouse_tile, map, towers, tower_count);
                        add_values_to_tower(towers, tower_button, tower_count);
                        tower_count++;
                        tower_button.is_placing_tower = false;
                    }
                }
                else if (SDL_PointInRect(&mouse_coords, &wave_button.tile) && !wave_button.is_wave_active)
                {
                    wave_button.is_wave_active = true;
                    start_wave(wave_counter, enemies, &enemy_count);
                }

                printf("placing towr active? :%d\n", tower_button.is_placing_tower);
                printf("wave active? : %d\n", wave_button.is_wave_active);
                printf("tower count: %d\n", tower_count);
                printf("first tower: (%d, %d) type: %d\n", towers[0].x, towers[0].y, towers[0].type); // vypise values towerky

                printf("\n");
            }
            else if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                {
                    SDL_GetWindowSize(window, &window_width, &window_height);

                    tile_size_width = (float)window_width / COLS;
                    tile_size_height = (float)window_height / ROWS;

                    tower_button.rect.x = (COLS - AMOUNT_OF_TOWER_TYPES) * tile_size_width;
                    tower_button.rect.y = (ROWS - 1) * tile_size_height;
                    tower_button.rect.w = AMOUNT_OF_TOWER_TYPES * tile_size_width;
                    tower_button.rect.h = tile_size_height;

                    wave_button.tile.x = (COLS - 1) * tile_size_width;
                    wave_button.tile.w = tile_size_width;
                    wave_button.tile.h = tile_size_height;

                    printf("width: %d\n", window_width);
                    printf("height: %d\n", window_height);
                }
            }
        }

        // delta time -- pouziti: pohyb enemy, shooting of tower
        now = SDL_GetPerformanceCounter();
        double deltaTime = (now - last) / (double)SDL_GetPerformanceFrequency();
        last = now;

        if (enemy_count > 0)
        {
            move_enemies(enemies, enemy_count, deltaTime);
        }

        // printf("enemy x: %f\n", enemies[0].x);
        // printf("enemy count: %d\n", enemy_count);

        draw_map(renderer, map, tile_size_width, tile_size_height, window_width, window_height);

        // double buffering
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

// program inicializuje mapu a pak na ni prida tlacitko na pridani towerky, pokud se na nej klikne, zapne se pokladani towerky,
// pokud potom uzivatel klikne na placable tile na mape tak se tam prida towerka, taky se potom prida do arraye towerek (towers),
// coz prida vsechnhy jeho hodnoty. zatim nejsou definitivni

// waves