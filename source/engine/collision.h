#ifndef COLLISION_H
#define COLLISION_H

#include "gmath.h"
#include <stdbool.h>

typedef struct {
  Vec2 size;
  Vec2 offset;
} Hitbox;

bool is_colliding_aabb(Vec2 a_pos, Vec2 a_size, Vec2 b_pos, Vec2 b_size);

// Hitbox methods
Hitbox hitbox_create(int offset_x, int offset_y, int width, int height);
bool is_colliding_hitbox(Vec2 a_pos, Hitbox a_box, Vec2 b_pos, Hitbox b_box);

#endif