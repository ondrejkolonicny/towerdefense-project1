#include "enemy.h"

#include "definitions.h"
#include <math.h>

static const Point path_anchors[] =
    {
        {0.5, 9.5},   // start
        {4.5, 9.5},   // up
        {4.5, 4.5},   // right
        {7.5, 4.5},   // down
        {7.5, 12.5},  // right
        {15.5, 12.5}, // up
        {15.5, 6.5},  // left
        {11.5, 6.5},  // up
        {11.5, 2.5},  // right
        {19.5, 2.5}   // end
};

static const int ANCHOR_COUNT = sizeof(path_anchors) / sizeof(path_anchors[0]);

void init_wave_btn(WaveBtn *wave_btn)
{
    wave_btn->tile.x = COLS - 1;
    wave_btn->tile.y = 0;
    wave_btn->is_wave_active = false;
}

// definition of waves

void start_wave(int wave_counter, Enemy enemies[MAX_ENEMIES], int *enemy_count)
{
    create_enemy(enemies, enemy_count);
}

void create_enemy(Enemy enemies[MAX_ENEMIES], int *enemy_count)
{

    enemies[*enemy_count].x = path_anchors[0].x;
    enemies[*enemy_count].y = path_anchors[0].y;
    enemies[*enemy_count].current_anchor = 1;
    enemies[*enemy_count].is_active = true;

    enemies[*enemy_count].speed = 3;

    (*enemy_count)++;
}

void move_enemies(Enemy enemies[MAX_ENEMIES], int *enemy_count, double delta_time, WaveBtn *wave_btn)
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

        float buffer = 0.02 * enemies[i].speed;

        float anchor_x = (path_anchors[enemies[i].current_anchor].x);
        float anchor_y = (path_anchors[enemies[i].current_anchor].y);

        if (fabsf(enemies[i].x - anchor_x) < buffer && fabsf(enemies[i].y - anchor_y) < buffer)
        {
            enemies[i].current_anchor++;

            enemies[i].x = anchor_x;
            enemies[i].y = anchor_y;
            if (enemies[i].current_anchor < ANCHOR_COUNT)
            {
                anchor_x = (path_anchors[enemies[i].current_anchor].x);
                anchor_y = (path_anchors[enemies[i].current_anchor].y);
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
                enemies[i].y += delta_time * enemies[i].speed;
            }
            else
            {
                enemies[i].y -= delta_time * enemies[i].speed;
            }

            enemies[i].x = anchor_x;
        }
        else if (fabsf(enemies[i].y - anchor_y) < buffer)
        {
            if (enemies[i].x < anchor_x)
            {
                enemies[i].x += delta_time * enemies[i].speed;
            }
            else
            {
                enemies[i].x -= delta_time * enemies[i].speed;
            }

            enemies[i].y = anchor_y;
        }
    }
}
