#ifndef ENEMY_H
#define ENEMY_H

#include "definitions.h"

typedef struct
{
    SDL_Point tile;
    bool is_wave_active;

} WaveBtn;

typedef struct
{

} Wave;

void init_wave_btn(WaveBtn *wave_btn);

typedef enum
{
    TYPE_SPEED,
    TYPE_HEALTH

} EnemyType;

typedef struct
{
    float x;
    float y;
    float speed;
    SDL_Point direction_vector;
    int current_anchor;
    int health;
    EnemyType enemy;
    bool is_active;

} Enemy;

void start_wave(int wave_counter, Enemy enemies[MAX_ENEMIES], int *enemy_count);
void create_enemy(Enemy enemies[MAX_ENEMIES], int *enemy_count);
void move_enemies(Enemy enemies[MAX_ENEMIES], int *enemy_count, double delta_time, WaveBtn *wave_btn);

#endif