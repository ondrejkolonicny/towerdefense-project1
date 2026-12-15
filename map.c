#include "map.h"

#include "definitions.h"
#include <string.h>

// copies init_map to map and then sets some default values for tiles
void init_map(Tile map[ROWS][COLS])
{
    Tile init_map[ROWS][COLS] =
        {
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_WATER}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_PATH}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
            {{TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}, {TYPE_GRASS}},
    };

    memcpy(map, init_map, sizeof(init_map));

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (map[i][j].type == TYPE_GRASS)
                map[i][j].is_buildable = true;
        }
    }

    map[ROWS - 1][COLS - 1].is_buildable = false; // towerRect
    map[ROWS - 1][COLS - 2].is_buildable = false;
    map[ROWS - 1][COLS - 3].is_buildable = false;

    map[0][COLS - 1].is_buildable = false; // waveBtn
}

// goes through types of tiles and adds seperate colours and fills them
void draw_map(SDL_Renderer *renderer, Tile map[ROWS][COLS], float tile_size_width, float tile_size_height, int window_width, int window_height)
{

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++) // musi se pak na konci predelat na textury, asi funkce na prirazeni jednotlivych textur jeste do tehle
        {
            if (map[i][j].type == TYPE_GRASS)
            {
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }

            else if (map[i][j].type == TYPE_PATH)
            {
                SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }

            else if (map[i][j].type == TYPE_WATER)
            {
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }

            if (i == ROWS - 1 && (j == COLS - 1 || j == COLS - 2 || j == COLS - 3)) // towerRect
            {
                SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }

            if (i == 0 && j == COLS - 1) // waveBtn
            {
                SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
                fill_tile(renderer, i, j, tile_size_width, tile_size_height, window_width, window_height);
            }
        }
    }
}

// fills a square at row, col of size size
void fill_tile(SDL_Renderer *renderer, int row, int col, float tile_size_width, float tile_size_height, int window_width, int window_height)
{
    int x = col * tile_size_width;
    int y = row * tile_size_height;

    int next_x = (col == COLS - 1) ? window_width : (int)((col + 1) * window_width);
    int next_y = (row == ROWS - 1) ? window_height : (int)((row + 1) * window_height);

    SDL_Rect current_tile = {
        .x = x,
        .y = y,
        .w = next_x - x,
        .h = next_y - y};

    SDL_RenderFillRect(renderer, &current_tile);
}