#include "engine/collision.h"
#include "engine/gmath.h"
#include "engine/input.h"
#include "engine/sprite.h"
#include "game/bullets.h"
#include "game/enemies.h"

#include <darkPurple.h>
#include <nave01.h>
#include <nds.h>
#include <ship.h>
#include <stdio.h>
#include <time.h>

#define MS_TO_FRAMES(ms) ((ms) * 60 / 1000)
#define GLYPH_WIDTH 8
#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192

#define SPEED 3

typedef struct {
  Vec2 position;
  Sprite sprt;
} PlayerShip;

void update_game(const InputState *input);
void render();

// game loop pattern
void reset_game();

// Collisions method
void check_bullet_hits(void);
void check_ship_hits(void);

// Player Controller
PlayerShip ship = {0};
void create_player_ship();
// estado do jogo
InputState g_input = {0};

int score = 0;
int bg = 0;
int scroll_y = 0;
bool game_over = false;

int main(int argc, char **argv) {
  srand(time(NULL));
  videoSetMode(MODE_0_2D);

  vramSetBankA(VRAM_A_MAIN_SPRITE);
  vramSetBankB(VRAM_B_MAIN_BG_0x06000000);
  oamInit(&oamMain, SpriteMapping_1D_32, false);

  ship.sprt = sprite_create(nave01Tiles, nave01TilesLen, SpriteSize_64x32);

  enemies_init();
  bullets_init();

  bg = bgInit(0, BgType_Text4bpp, BgSize_T_256x256, 0, 1);

  dmaCopy(nave01Pal, SPRITE_PALETTE, nave01PalLen);

  dmaCopy(darkPurpleTiles, bgGetGfxPtr(bg), darkPurpleTilesLen);
  dmaCopy(darkPurpleMap, bgGetMapPtr(bg), darkPurpleMapLen);
  dmaCopy(darkPurplePal, BG_PALETTE, darkPurplePalLen);
  create_player_ship();

  consoleDemoInit();

  for (;;) {
    swiWaitForVBlank();
    oamUpdate(&oamMain);
    process_input(&g_input);
    update_game(&g_input);
    render();
  }
} // fecha o main

void update_game(const InputState *input) {
  // check game over
  Vec2 ship_size = sprite_size_px(&ship.sprt);

  if (game_over) {
    if (is_action_just_pressed(input, KEY_START)) {
      reset_game();
    }
    return;
  }

  if (is_action_just_pressed(input, KEY_A)) {
    Vec2 origin =
        vec2_create(ship.position.x + (ship_size.x >> 1), ship.position.y);

    bullets_fire(origin);
  }

  if (input->held & KEY_LEFT)
    ship.position.x -= SPEED;

  if (input->held & KEY_RIGHT)
    ship.position.x += SPEED;

  if (input->held & KEY_UP) {
    ship.position.y -= SPEED;
  }

  if (input->held & KEY_DOWN) {
    ship.position.y += SPEED;
  }

  if (ship.position.y < 0) {
    ship.position.y = 0;
  }

  if (ship.position.y > SCREEN_HEIGHT - ship_size.y) {
    ship.position.y = SCREEN_HEIGHT - ship_size.y;
  }

  if (ship.position.x < 0) {
    ship.position.x = 0;
  }

  if (ship.position.x > SCREEN_WIDTH - ship_size.x) {
    ship.position.x = SCREEN_WIDTH - ship_size.x;
  }
  // mover
  bullets_update();
  enemies_update();

  // colisões
  check_bullet_hits();
  check_ship_hits();

  scroll_y = (scroll_y - 1) & 255; // de 0 a 255, voltando sozinho
}
void render(void) {
  // render method
  consoleClear();
  sprites_reset();
  bgSetScroll(bg, 0, scroll_y);
  bgUpdate();

  draw_sprite(&ship.sprt, ship.position, 0);
  bullets_draw();
  enemies_draw();

  printf("Total Score: %d\n", score);

  if (game_over) {
    printf("GAME OVER!!\n");
  }
}

void reset_game() {
  game_over = false;
  score = 0;
  create_player_ship();
  bullets_reset();
  enemies_reset();
}

void create_player_ship() { ship.position = vec2_create(100, 168); };

void check_bullet_hits(void) {

  // checks collision bullet with enemies
  Bullet *bullets = bullets_get();
  Enemy *enemies = enemies_get();

  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].is_active) {
      Vec2 bullet_sprt_size = sprite_size_px(bullets[i].sprt);

      for (int j = 0; j < MAX_ENEMIES; j++) {
        if (enemies[j].is_active) {
          Vec2 enemy_sprt_size = sprite_size_px(enemies[j].sprt);
          bool is_collided =
              is_colliding_aabb(bullets[i].position, bullet_sprt_size,
                                enemies[j].position, enemy_sprt_size);

          if (is_collided) {
            enemies[j].is_active = false;
            bullets[i].is_active = false;
            score += 1;
            break;
          }
        }
      }
    }
  }
}

void check_ship_hits(void) {
  Enemy *enemies = enemies_get();
  Vec2 ship_size = sprite_size_px(&ship.sprt);
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].is_active) {

      Vec2 enemy_sprt_size = sprite_size_px(enemies[i].sprt);
      bool is_collided = is_colliding_aabb(enemies[i].position, enemy_sprt_size,
                                           ship.position, ship_size);

      if (is_collided) {
        enemies[i].is_active = false;
        game_over = true;
        break;
      }
    }
  }
}