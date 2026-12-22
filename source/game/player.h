#ifndef PLAYER_H
#define PLAYER_H

#include "engine/collision.h"
#include "engine/gmath.h"
#include "engine/input.h"
#include "engine/sprite.h"

#define PLAYER_SPEED 3

typedef struct {
  Vec2 position;
  Sprite sprt;
  Hitbox hitbox;
} PlayerShip;

void player_init(void);
void player_update(const InputState *input);
void player_draw(void);
void player_reset(void);
PlayerShip *player_get(void);

#endif