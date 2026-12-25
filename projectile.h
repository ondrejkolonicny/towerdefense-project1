#ifndef PROJECTILE_H
#define PROJECTILE_H

#include "definitions.h"
#include "enemy.h"
#include "tower.h"
#include <math.h>

void assign_enemy(TowerState *t_struct, EnemyStruct *e_struct);

#endif

// i need to first decide which enemies are in the tower's area and then decide which of them is closest/first
// after that i need to add its index to the tower and then check, whether its in the range on every move
// then easy peasy just create a line and decide how to calculate damage