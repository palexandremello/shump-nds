#ifndef GMATH_H
#define GMATH_H

typedef struct {
  int x;
  int y;
} Vec2;

typedef struct {
  int x;
  int y;
  int z;
} Vec3;

// Vec2 functions
Vec2 vec2_create(int x, int y);

// Interpolations
int lerpi(int start, int end, int t);
float lerpf(float start, float end, float t);

#endif