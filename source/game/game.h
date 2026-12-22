#ifndef GAME_H
#define GAME_H

#include "engine/input.h"
void game_init(void);
void game_update(const InputState *input);
void game_render(void);

#endif