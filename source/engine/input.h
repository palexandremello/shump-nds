#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  uint32_t down;
  uint32_t up;
  uint32_t held;
} InputState;

bool is_action_just_pressed(const InputState *input, uint32_t key);
bool is_action_pressed(const InputState *input, uint32_t key);
bool is_action_released(const InputState *input, uint32_t key);
void process_input(InputState *input);

#endif