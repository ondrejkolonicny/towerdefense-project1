#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <stdbool.h>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

// width, height, tile_size
#define ROWS 15
#define COLS 20
#define AMOUNT_OF_TOWER_TYPES 3
#define MAX_ENEMIES 100

typedef struct
{
    float x;
    float y;
} Point;

#endif