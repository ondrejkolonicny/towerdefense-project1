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

    SDL_Window *window = SDL_CreateWindow(
        "main window", // title
        100,
        100,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN // idk asi ze se otever to okno
    );

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC

    ); // accelrated pozuiva gpu vsync at to jede na 60fps

    TowerBtnRect tower_button = {
        .rect = {(COLS - AMOUNT_OF_TOWER_TYPES) * TILE_SIZE, (ROWS - 1) * TILE_SIZE, AMOUNT_OF_TOWER_TYPES * TILE_SIZE, TILE_SIZE},
        .is_placing_tower = false,
    };

    WaveBtn wave_button = {
        .tile = {(COLS - 1) * TILE_SIZE, 0, TILE_SIZE, TILE_SIZE},
        .is_wave_active = false,
    };

    Tile map[ROWS][COLS] = {0};
    init_map(map);

    SDL_Event event = {};
    int running = 1;

    Tower towers[ROWS * COLS] = {0};
    int tower_count = 0;

    Enemy enemies[MAX_ENEMIES] = {0};
    int enemy_count = 0;
    int wave_counter = 0;
    // pri kazde wavce se zapne nejaky active_wave a pricte to do wave_counter

    Uint64 last = SDL_GetPerformanceCounter();
    Uint64 now;

    while (running == 1)
    {
        while (SDL_PollEvent(&event))
        {

            if (event.type == SDL_QUIT)
                running = 0;

            else if (event.button.type == SDL_MOUSEBUTTONUP)
            {
                SDL_Point mouse_coords = {
                    .x = event.button.x,
                    .y = event.button.y,
                };

                SDL_Point mouse_tile = {
                    .x = mouse_coords.x / TILE_SIZE, // columns
                    .y = mouse_coords.y / TILE_SIZE, // rows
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

        draw_map(renderer, map);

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