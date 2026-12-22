#include "functions.h"

#include "definitions.h"

bool are_points_equal(SDL_Point a, SDL_Point b)
{
    return a.x == b.x && a.y == b.y;
}