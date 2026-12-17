#include "enemy.h"

#include "definitions.h"
#include <stdlib.h>
#include <math.h>

static const PathAnchor path_anchors[] =
    {
        {0, 9},   // start
        {4, 9},   // up
        {4, 4},   // right
        {7, 4},   // down
        {7, 12},  // right
        {15, 12}, // up
        {15, 6},  // left
        {11, 6},  // up
        {11, 2},  // right
        {19, 2}   // end
};

static const int ANCHOR_COUNT = sizeof(path_anchors) / sizeof(path_anchors[0]);

void update_wave_btn_rect(WaveBtn *wave_btn, float tile_size_w, float tile_size_h)
{
    wave_btn->tile.x = (COLS - 1) * tile_size_w;
    wave_btn->tile.y = 0;
    wave_btn->tile.w = tile_size_w;
    wave_btn->tile.h = tile_size_h;
}

void init_wave_btn(WaveBtn *wave_btn, float tile_size_w, float tile_size_h)
{
    update_wave_btn_rect(wave_btn, tile_size_w, tile_size_h);
    wave_btn->is_wave_active = false;
}

// something that defines waves

// something that defines the path that the enemise take !!

void start_wave(int wave_counter, Enemy enemies[MAX_ENEMIES], int *enemy_count, float tile_size_w, float tile_size_h)
{
    create_enemy(enemies, enemy_count, tile_size_w, tile_size_h);
}

void create_enemy(Enemy enemies[MAX_ENEMIES], int *enemy_count, float tile_size_w, float tile_size_h)
{

    enemies[*enemy_count].x = path_anchors[0].col * tile_size_w + tile_size_w / 2;
    enemies[*enemy_count].y = path_anchors[0].row * tile_size_h + tile_size_h / 2;
    enemies[*enemy_count].speed = 3 * ((tile_size_w + tile_size_h) / 2);
    enemies[*enemy_count].current_anchor = 1;
    enemies[*enemy_count].is_active = true;

    (*enemy_count)++;
}

void update_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, float tile_size_w, float tile_size_h, float old_w, float old_h)
{
    double x_scale = (double)tile_size_w / old_w;
    double y_scale = (double)tile_size_h / old_h;

    for (int i = 0; i < enemy_count; i++)
    {
        enemies[i].x *= x_scale;
        enemies[i].y *= y_scale;
        enemies[i].speed = 3 * (tile_size_w + tile_size_h) / 2;
    }
}

void move_enemies(Enemy enemies[MAX_ENEMIES], int *enemy_count, double deltaTime, float tile_size_w, float tile_size_h, WaveBtn *wave_btn)
{
    int inactive_enemies = 0;
    for (int i = 0; i < *enemy_count; i++)
    {

        if (!enemies[i].is_active)
        {
            inactive_enemies++;
            if (inactive_enemies >= *enemy_count && *enemy_count != 0)
            {
                printf("wave over\n");
                wave_btn->is_wave_active = false;
                memset(enemies, 0, *enemy_count * sizeof(enemies[0]));
                *enemy_count = 0;
                break;
            }
            continue;
        }

        float min_tile = (tile_size_w < tile_size_h) ? tile_size_w : tile_size_h;
        float buffer = min_tile * 0.1;

        int anchor_col = path_anchors[enemies[i].current_anchor].col;
        int anchor_row = path_anchors[enemies[i].current_anchor].row;
        float anchor_x = anchor_col * tile_size_w + tile_size_w / 2;
        float anchor_y = anchor_row * tile_size_h + tile_size_h / 2;

        if (fabsf(enemies[i].x - anchor_x) < buffer && fabsf(enemies[i].y - anchor_y) < buffer)
        {
            enemies[i].current_anchor++;

            enemies[i].x = anchor_x;
            enemies[i].y = anchor_y;
            if (enemies[i].current_anchor < ANCHOR_COUNT)
            {
                anchor_x = (path_anchors[enemies[i].current_anchor].col) * tile_size_w + tile_size_w / 2;
                anchor_y = (path_anchors[enemies[i].current_anchor].row) * tile_size_h + tile_size_h / 2;
            }
        }

        if (enemies[i].current_anchor >= ANCHOR_COUNT)
        {
            enemies[i].is_active = false;
            continue;
        }

        if (fabsf(enemies[i].x - anchor_x) < buffer)
        {
            if (enemies[i].y < anchor_y)
            {
                enemies[i].y += deltaTime * enemies[i].speed;
            }
            else
            {
                enemies[i].y -= deltaTime * enemies[i].speed;
            }

            enemies[i].x = anchor_x;
        }
        else if (fabsf(enemies[i].y - anchor_y) < buffer)
        {
            if (enemies[i].x < anchor_x)
            {
                enemies[i].x += deltaTime * enemies[i].speed;
            }
            else
            {
                enemies[i].x -= deltaTime * enemies[i].speed;
            }

            enemies[i].y = anchor_y;
        }
    }
}

void draw_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, SDL_Renderer *renderer)
{
    for (int i = 0; i < enemy_count; i++)
    {
        if (!enemies[i].is_active)
        {
            continue;
        }

        int x = enemies[i].x;
        int y = enemies[i].y;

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