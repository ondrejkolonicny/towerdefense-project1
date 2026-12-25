#ifndef ENEMY_H
#define ENEMY_H

#include "definitions.h"
#include "tower.h"
#include <math.h>

#define ENEMY_TYPE_COUNT 3
#define MAX_GROUPS_PER_WAVE 8

extern const Point path_anchors[];

typedef struct
{
    float speed;
    float health;
} EnemyStats;

typedef struct
{
    SDL_Point tile;
} WaveBtn;

void init_wave_btn(WaveBtn *wave_btn);

typedef enum
{
    ENEMY_BASIC,
    ENEMY_SPEED,
    ENEMY_HEALTH

} EnemyType;

typedef struct
{
    EnemyType type;
    int amount;
} NumOfTypes;

typedef struct
{
    NumOfTypes count[MAX_GROUPS_PER_WAVE];
    float delay;
} WaveDef;

typedef struct
{
    float x;
    float y;
    SDL_Point direction_vector;
    int current_anchor;
    float speed;
    float health;
    EnemyType type;
    bool is_active;

} Enemy;

typedef struct
{
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} EnemyStruct;

typedef struct
{
    EnemyStruct enemy_group;
    int wave_counter;
    bool is_wave_active;
    float spawn_timer;
    int total_enemies;
    int active_enemies;
    int group_index;
    int spawned_in_group;
} WaveState;

void start_wave(WaveState *wave);
void create_enemy(WaveState *wave);
void update_spawning(WaveState *wave, double delta_time);
void move_enemies(WaveState *wave, double delta_time, WaveBtn *wave_btn, PlayerState *player);
int count_enemies(int wave_count);
void damage_enemies(TowerState t_struct, EnemyStruct *e_struct, double delta_time);
void disable_unhealthy(TowerState *t_struct, EnemyStruct *e_struct);

#endif