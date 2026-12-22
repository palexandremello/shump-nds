#include "gmath.h"

Vec2 vec2_create(int x, int y) { return (Vec2){x, y}; }

int lerpi(int start, int end, int t) {
  return (start * (4096 - t) + end * t) / 4096;
}
