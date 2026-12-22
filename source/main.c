#include "engine/input.h"
#include "game/game.h"
#include <nds.h>
#include <stdio.h>
#include <time.h>

#define MS_TO_FRAMES(ms) ((ms) * 60 / 1000)
#define GLYPH_WIDTH 8

// estado do jogo
InputState g_input = {0};

int main(int argc, char **argv) {


  
  srand(time(NULL));
  videoSetMode(MODE_0_2D);

  vramSetBankA(VRAM_A_MAIN_SPRITE);
  vramSetBankB(VRAM_B_MAIN_BG_0x06000000);

  game_init();

  for (;;) {
    swiWaitForVBlank();
    oamUpdate(&oamMain);
    process_input(&g_input);
    game_update(&g_input);
    game_render();
  }
} // fecha o main
