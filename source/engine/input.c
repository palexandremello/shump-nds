#include "input.h"
#include "nds.h"

void process_input(InputState *input) {
  scanKeys();
  input->held = keysHeld();
  input->down = keysDown();
}

bool is_action_just_pressed(const InputState *input, uint32_t key) {
  return (input->down & key) != 0;
}
