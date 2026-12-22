#include "sprite.h"

static int oam_cursor = 0;

void sprites_reset(void) {
  oamClear(&oamMain, 0, 0);
  oam_cursor = 0;
}

static int sprite_alloc(void) {
  /// Check if oam_cursor (actual sprite slot) has reached the MAX_SPRITEs limit
  // If does not reached, return current cursor has available slot and step into
  // new slot If has reached so return -1, because its not possible to add more
  // sprites
  if (oam_cursor < MAX_SPRITES) {
    int available_slot = oam_cursor;
    oam_cursor++;
    return available_slot;
  }

  return -1;
}

Sprite sprite_create(const void *tiles, u32 tiles_len, SpriteSize size) {
  Sprite sprite = {0};

  sprite.gfx = oamAllocateGfx(&oamMain, size, SpriteColorFormat_16Color);
  sprite.size = size;
  dmaCopy(tiles, sprite.gfx, tiles_len);
  return sprite;
}

Vec2 sprite_size_px(const Sprite *sprite) {
  Vec2 v = {0};

  switch (sprite->size) {
  case SpriteSize_16x16: {
    v = vec2_create(16, 16);
    break;
  }

  case SpriteSize_8x8: {
    v = vec2_create(8, 8);
    break;
  }

  case SpriteSize_32x32: {
    v = vec2_create(32, 32);
    break;
  }

  case SpriteSize_64x32: {
    v = vec2_create(64, 32);
    break;
  }

  case SpriteSize_8x16: {
    v = vec2_create(8, 16);
  }

  default: {
    break;
  }
  }
  return v;
}

void draw_sprite(const Sprite *sprite, Vec2 position, int pallete) {
  int slot = sprite_alloc();

  if (slot == -1)
    return;

  oamSet(&oamMain, slot, position.x, position.y, 0, pallete, sprite->size,
         SpriteColorFormat_16Color, sprite->gfx, -1, false, false, false, false,
         false);
}