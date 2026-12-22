#ifndef TWEEN_H
#define TWEEN_H

typedef struct {
  int start;
  int end;
  int duration;
  int elapsed;
} Tween;

// Tween - Animations
void tween_start(Tween *tween, int start, int end, int duration);
void tween_update(Tween *tween);
int tween_value(const Tween *tween);

#endif