#include "projectile.h"

void assign_enemy(TowerState *t_struct, EnemyStruct *e_struct)
{
    for (int t = 0; t < t_struct->tower_count; t++)
    {
        int anchor = -1;
        Point coords = {0};
        int e_index = -1;
        for (int e = 0; e < e_struct->enemy_count; e++)
        {
            if (!e_struct->enemies[e].is_active)
            {
                continue;
            }

            float x = t_struct->towers[t].x - e_struct->enemies[e].x;
            float y = t_struct->towers[t].y - e_struct->enemies[e].y;
            float dist_reach = sqrtf(x * x + y * y);

            if (dist_reach <= t_struct->towers[t].radius)
            {
                if (e_struct->enemies[e].current_anchor > anchor)
                {

                    anchor = e_struct->enemies[e].current_anchor;

                    coords.x = e_struct->enemies[e].x;
                    coords.y = e_struct->enemies[e].y;
                    e_index = e;
                }
                else if (e_struct->enemies[e].current_anchor == anchor)
                {
                    Point last_dist = {0};
                    Point cur_dist = {0};

                    last_dist.x = fabsf(coords.x - path_anchors[anchor].x);
                    last_dist.y = fabsf(coords.y - path_anchors[anchor].y);
                    cur_dist.x = fabsf(e_struct->enemies[e].x - path_anchors[anchor].x);
                    cur_dist.y = fabsf(e_struct->enemies[e].y - path_anchors[anchor].y);

                    if (cur_dist.x < last_dist.x || cur_dist.y < last_dist.y)
                    {
                        coords.x = e_struct->enemies[e].x;
                        coords.y = e_struct->enemies[e].y;
                        e_index = e;
                    }
                }
            }
        }
        t_struct->towers[t].enemy_index = e_index;
    }
}

// pokud je v reachi a pokud je anchor vetsi nez ten predchozi pak se nadefinuji hodnoty potom pokud je stejny tak se urci vzdalenost predchoziho a tohoto k anchoru a zjisti se ktera je mensi jinak nic

// potrebuju assignout strileni jen tehdy kdyz je nejaka v distance a zaroven je vetsi nez od te minule anchor
// a pokud je stejny tak pokud je blize k anchoru