#ifndef DEFINITIONS_H
#define DEFINITIONS_H

#include <stdbool.h>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

// width, height, tile_size
#define STARTING_W 800
#define STARTING_H 600
#define ROWS 15
#define COLS 20
#define MAX_ENEMIES 100

typedef struct
{
    SDL_Renderer *renderer;
    int window_w;
    int window_h;
    float tile_size_w;
    float tile_size_h;
} GameWindow;

typedef struct
{
    int player_health;
    int player_money;
} PlayerState;

typedef struct
{
    float x;
    float y;
} Point;

#endif