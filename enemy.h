#ifndef ENEMY_H
#define ENEMY_H

#include "definitions.h"

typedef struct
{
    SDL_Rect tile;
    bool is_wave_active;

} WaveBtn;

typedef struct
{

} Wave;

void update_wave_btn_rect(WaveBtn *wave_btn, float tile_size_w, float tile_size_h);
void init_wave_btn(WaveBtn *wave_btn, float tile_size_w, float tile_size_h);

// path

typedef struct
{
    int col;
    int row;
} PathAnchor;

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
    int health;
    EnemyType enemy;
    int current_anchor;
    bool is_active;

} Enemy;

void start_wave(int wave_counter, Enemy enemies[MAX_ENEMIES], int *enemy_count, float tile_size_w, float tile_size_h);
void create_enemy(Enemy enemies[MAX_ENEMIES], int *enemy_count, float tile_size_w, float tile_size_h);
void update_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, float tile_size_w, float tile_size_h, float old_w, float old_h);
void move_enemies(Enemy enemies[MAX_ENEMIES], int *enemy_count, double deltaTime, float tile_size_w, float tile_size_h, WaveBtn *wave_btn);
void draw_enemies(Enemy enemies[MAX_ENEMIES], int enemy_count, SDL_Renderer *renderer);

#endif