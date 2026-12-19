#ifndef MAP_H
#define MAP_H

#include "definitions.h"

typedef enum
{
    TYPE_GRASS,
    TYPE_PATH,
    TYPE_WATER

} TileType;

typedef struct
{
    TileType type;
    bool has_tower;
    bool is_buildable;

} Tile;

void init_map(Tile map[ROWS][COLS]);

#endif