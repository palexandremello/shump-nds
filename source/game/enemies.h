#ifndef ENEMIES_H
#define ENEMIES_H

#include "engine/gmath.h"
#include "engine/sprite.h"

#define MAX_ENEMIES 16
#define ENEMY_SPEED 2

typedef struct {
  Vec2 position;
  const Sprite *sprt;
  bool is_active;
} Enemy;

void enemies_init();
void enemies_update();
void enemies_draw();
void enemies_reset();

Enemy *enemies_get(void);

#endif