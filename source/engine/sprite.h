#ifndef SPRITE_H
#define SPRITE_H

#include "engine/gmath.h"
#include "nds.h"

#define MAX_SPRITES 128

typedef struct {
  u16 *gfx;
  SpriteSize size;
} Sprite;

// graphics functions
Sprite sprite_create(const void *tiles, u32 tiles_len, SpriteSize size);
void sprites_reset(void);
void draw_sprite(const Sprite *sprite, Vec2 position, int pallete);
Vec2 sprite_size_px(const Sprite *sprite);

#endif