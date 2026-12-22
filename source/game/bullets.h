#ifndef BULLETS_H
#define BULLETS_H

#include "engine/collision.h"
#include "engine/sprite.h"
#define MAX_BULLETS 16
#define BULLET_SPEED 10

typedef struct {
  Vec2 position;
  const Sprite *sprt;
  Hitbox hitbox;
  bool is_active;
} Bullet;

// Bullet methods
void bullets_init();
void bullets_fire(Vec2 origin);
void bullets_update();
void bullets_draw();
void bullets_reset();

Bullet *bullets_get(void);

#endif