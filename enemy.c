#include "enemy.h"

#include "definitions.h"

// something that defines waves

// something that defines the path that the enemise take

void start_wave(int wave_counter, Enemy enemies[MAX_ENEMIES], int *enemy_count)
{
    create_enemy(enemies, enemy_count);
}

void create_enemy(Enemy enemies[MAX_ENEMIES], int *enemy_count)
{
    enemies[*enemy_count].x = 9.0 * TILE_SIZE + TILE_SIZE / 2;
    enemies[*enemy_count].y = 0.0;

    (*enemy_count)++;
}

void move_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, double deltaTime)
{
    for (int i = 0; i < enemy_count; i++)
    {
        enemies[i].x += 1 * deltaTime;
    }
}

void draw_enemies()
{
}