#include "enemy.h"

const Point path_anchors[] =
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

static const WaveDef WAVE_DEF[] = {
    {.count = {{ENEMY_BASIC, 5}}, .delay = 0.5f},
    {.count = {{ENEMY_BASIC, 7}, {ENEMY_HEALTH, 3}}, .delay = 0.4f},
    {.count = {{ENEMY_HEALTH, 2}, {ENEMY_BASIC, 5}, {ENEMY_SPEED, 2}, {ENEMY_BASIC, 4}}, .delay = 0.6f}};

const EnemyStats ENEMY_STATS[] = {
    [ENEMY_BASIC] = {.health = 150, .speed = 4},
    [ENEMY_HEALTH] = {.health = 250, .speed = 3},
    [ENEMY_SPEED] = {.health = 100, .speed = 6}};

void init_wave_btn(WaveBtn *wave_btn)
{
    wave_btn->tile.x = COLS - 1;
    wave_btn->tile.y = 0;
}

void start_wave(WaveState *wave)
{
    wave->active_enemies = 0;
    wave->group_index = 0;
    wave->spawned_in_group = 0;

    int wave_count = wave->wave_counter;
    wave->total_enemies = count_enemies(wave_count);
    wave->spawn_timer = WAVE_DEF[wave_count].delay;
}

void update_spawning(WaveState *wave, double delta_time)
{
    wave->spawn_timer -= delta_time;
    int wave_count = wave->wave_counter;

    if (wave->spawn_timer <= 0 && wave->active_enemies < wave->total_enemies)
    {
        if (wave->spawned_in_group >= WAVE_DEF[wave_count].count[wave->group_index].amount)
        {
            wave->spawned_in_group = 0;
            wave->group_index++;
        }
        create_enemy(wave);
        wave->spawned_in_group++;
        wave->active_enemies++;
        wave->spawn_timer = WAVE_DEF[wave_count].delay;
    }
}

void create_enemy(WaveState *wave)
{
    int enemy_count = wave->enemy_group.enemy_count;
    if (enemy_count >= MAX_ENEMIES)
    {
        return;
    }
    Enemy *enemy = &wave->enemy_group.enemies[enemy_count];

    enemy->x = path_anchors[0].x;
    enemy->y = path_anchors[0].y;
    enemy->current_anchor = 1;
    enemy->is_active = true;

    int type = WAVE_DEF[wave->wave_counter].count[wave->group_index].type;
    enemy->health = ENEMY_STATS[type].health;
    enemy->speed = ENEMY_STATS[type].speed; // 3 tiles/s

    wave->enemy_group.enemy_count++;
}

void move_enemies(WaveState *wave, double delta_time, WaveBtn *wave_btn, PlayerState *player)
{
    EnemyStruct *enemy_group = &wave->enemy_group;
    int *enemy_count = &enemy_group->enemy_count;

    int inactive_enemies = 0;
    for (int i = 0; i < *enemy_count; i++)
    {
        Enemy *enemy = &enemy_group->enemies[i];

        if (!enemy->is_active)
        {
            inactive_enemies++;
            if (wave->total_enemies > 0 && inactive_enemies >= wave->total_enemies)
            {
                printf("\nwave over\n");
                printf("health: %d\n", player->player_health);
                wave->is_wave_active = false;
                wave->wave_counter++;
                memset(enemy_group->enemies, 0, sizeof(enemy_group->enemies));
                *enemy_count = 0;
                break;
            }
            continue;
        }

        float dist_x = path_anchors[enemy->current_anchor].x - enemy->x;
        float dist_y = path_anchors[enemy->current_anchor].y - enemy->y;
        float move_dist = enemy->speed * delta_time;

        if (move_dist >= fabsf(dist_x) + fabsf(dist_y))
        {
            enemy->x = path_anchors[enemy->current_anchor].x;
            enemy->y = path_anchors[enemy->current_anchor].y;
            enemy->current_anchor++;
        }
        else if (dist_x != 0)
        {
            enemy->x += dist_x > 0 ? move_dist : -move_dist;
        }
        else
        {
            enemy->y += dist_y > 0 ? move_dist : -move_dist;
        }

        if (enemy->current_anchor >= ANCHOR_COUNT)
        {
            player->player_health -= 1 * enemy->health;
            enemy->is_active = false;
        }
    }
}

int count_enemies(int wave_count)
{
    int count = 0;
    int i = 0;
    for (; i < MAX_GROUPS_PER_WAVE; i++)
    {
        if (WAVE_DEF[wave_count].count[i].amount == 0)
        {
            if (i == 0)
            {
                return 0;
            }
            break;
        }
        count += WAVE_DEF[wave_count].count[i].amount;
    }
    return count;
}

void damage_enemies(TowerState t_struct, EnemyStruct *e_struct, double delta_time)
{
    for (int t = 0; t < t_struct.tower_count; t++)
    {

        if (t_struct.towers[t].enemy_index >= 0)
        {
            e_struct->enemies[t_struct.towers[t].enemy_index].health -= delta_time * t_struct.towers[t].attack_damage;
        }
    }
}

void disable_unhealthy(TowerState *t_struct, EnemyStruct *e_struct)
{
    for (int e = 0; e < e_struct->enemy_count; e++)
    {
        if (e_struct->enemies[e].health < 0)
        {
            e_struct->enemies[e].is_active = false;
            for (int t = 0; t < t_struct->tower_count; t++)
            {
                if (t_struct->towers[t].enemy_index == e)
                {
                    t_struct->towers[t].enemy_index = -1;
                }
            }
        }
    }
}