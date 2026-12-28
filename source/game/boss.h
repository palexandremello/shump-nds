#ifndef BOSS_H
#define BOSS_H

#include "engine/collision.h"
#include "engine/gmath.h"
#include "engine/sprite.h"
#include "game/enemies.h"

#define MAX_BOSS 1
#define BOSS_SPEED 2


void boss_init(void);
void boss_update(void);
void boss_draw(void);
void boss_reset(void);

Enemy *boss_get(void);


#endif