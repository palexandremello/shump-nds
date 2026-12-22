#ifndef COLLISION_H
#define COLLISION_H

#include "gmath.h"
#include <stdbool.h>

bool is_colliding_aabb(Vec2 a_pos, Vec2 a_size, Vec2 b_pos, Vec2 b_size);

#endif