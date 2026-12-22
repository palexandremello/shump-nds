#ifndef DEBUG_H
#define DEBUG_H

#include "engine/collision.h"
#include "engine/gmath.h"

void debug_init(void);
void debug_draw_hitbox(Vec2 pos, Hitbox box);

#endif