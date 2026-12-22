#ifndef ENEMIES_H
#define ENEMIES_H

#include "engine/collision.h"
#include "engine/gmath.h"
#include "engine/sprite.h"

#define MAX_ENEMIES 16
#define ENEMY_SPEED 2

typedef struct {
  Vec2 position;
  const Sprite *sprt;
  Hitbox hitbox;
  bool is_active;
} Enemy;

void enemies_init(void);
void enemies_update(void);
void enemies_draw(void);
void enemies_reset(void);

Enemy *enemies_get(void);

#endif