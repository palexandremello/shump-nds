#include "tween.h"
#include "gmath.h"

void tween_start(Tween *tween, int start, int end, int duration) {
  tween->start = start;
  tween->end = end;
  tween->duration = duration;
  tween->elapsed = 0;
}

int tween_value(const Tween *tween) {
  if (tween->duration == 0) {
    return tween->end;
  }
  int t = tween->elapsed * 4096 / tween->duration;

  return lerpi(tween->start, tween->end, t);
}
void tween_update(Tween *tween) {

  if (tween->elapsed < tween->duration) {
    tween->elapsed += 1;
  }
}
