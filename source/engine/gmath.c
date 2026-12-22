#include "gmath.h"

Vec2 vec2_create(int x, int y) { return (Vec2){x, y}; }

Vec2 vec2_add(Vec2 a, Vec2 b) { return (Vec2){.x = a.x + b.x, .y = a.y + b.y}; }

Vec2 vec2_scale(Vec2 a, int factor) {
  return (Vec2){.x = a.x * factor, .y = a.y * factor};
}
int lerpi(int start, int end, int t) {
  return (start * (4096 - t) + end * t) / 4096;
}
