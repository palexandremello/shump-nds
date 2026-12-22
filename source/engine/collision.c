
#include "collision.h"

bool is_colliding_aabb(Vec2 a_pos, Vec2 a_size, Vec2 b_pos, Vec2 b_size) {
  int a_left = a_pos.x;
  int a_right = a_pos.x + a_size.x;
  int a_top = a_pos.y;
  int a_bottom = a_pos.y + a_size.y;

  int b_left = b_pos.x;
  int b_right = b_pos.x + b_size.x;

  int b_top = b_pos.y;
  int b_bottom = b_pos.y + b_size.y;

  // return true
  // (Aright > Bleft) && (Aleft < Bright) && (Atop < Bbot) && (Abot > Btop)
  return ((a_right > b_left) && (a_left < b_right)) &&
         ((a_top < b_bottom) && (a_bottom > b_top));
}

Hitbox hitbox_create(int offset_x, int offset_y, int width, int height) {
  Vec2 offset = vec2_create(offset_x, offset_y);
  Vec2 size = vec2_create(width, height);

  return (Hitbox){.offset = offset, .size = size};
}

bool is_colliding_hitbox(Vec2 a_pos, Hitbox a_box, Vec2 b_pos, Hitbox b_box) {
  Vec2 a = vec2_add(a_pos, a_box.offset);
  Vec2 b = vec2_add(b_pos, b_box.offset);

  return is_colliding_aabb(a, a_box.size, b, b_box.size);
}
