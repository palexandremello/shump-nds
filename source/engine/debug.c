#include "debug.h"
#include "engine/sprite.h"

static Sprite dot_sprite;

static const u8 dot_tiles[32] = {1};

void debug_init(void) {
  dot_sprite = sprite_create(dot_tiles, sizeof(dot_tiles), SpriteSize_8x8);
  SPRITE_PALETTE[16 * 15 + 1] = RGB15(0, 31, 0);
}

void debug_draw_hitbox(Vec2 pos, Hitbox box) {
  Vec2 top_left = vec2_create(pos.x + box.offset.x, pos.y + box.offset.y);
  Vec2 top_right = vec2_create(top_left.x + box.size.x - 1, top_left.y);
  Vec2 bottom_left = vec2_create(top_left.x, top_left.y + box.size.y - 1);
  Vec2 bottom_right =
      vec2_create(top_left.x + box.size.x - 1, top_left.y + box.size.y - 1);

  draw_sprite(&dot_sprite, top_left, 15);
  draw_sprite(&dot_sprite, top_right, 15);
  draw_sprite(&dot_sprite, bottom_left, 15);
  draw_sprite(&dot_sprite, bottom_right, 15);
}