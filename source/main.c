#include "engine/collision.h"
#include "engine/gmath.h"
#include "engine/input.h"
#include "engine/sprite.h"
#include <bullet.h>
#include <darkPurple.h>
#include <enemy.h>
#include <nave01.h>
#include <nds.h>
#include <ship.h>
#include <stdio.h>
#include <time.h>
#include <tiro01.h>

#define MS_TO_FRAMES(ms) ((ms) * 60 / 1000)
#define GLYPH_WIDTH 8
#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192
#define MAX_ENEMIES 16

#define SPEED 2

#define ENEMY_BULLET_SPEED 2
#define ENEMY_SPEED 2

typedef struct {
  Vec2 position;
  const Sprite *sprt;
  bool is_active;
} Enemy;

typedef struct {
  Vec2 position;
  Sprite sprt;
} PlayerShip;

void update_game(const InputState *input);
void render();

// game loop pattern
void reset_game();

// Enemy Methods
void update_enemies();
void reset_enemies();

// Player Controller
PlayerShip ship = {0};
void create_player_ship();
// estado do jogo
InputState g_input = {0};

Sprite enemy_sprt = {0};
Enemy enemies[MAX_ENEMIES];

int enemy_spawn_timer = 60;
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

  bullet_sprite = sprite_create(tiro01Tiles, tiro01TilesLen, SpriteSize_64x32);
  enemy_sprt = sprite_create(enemyTiles, enemyTilesLen, SpriteSize_32x32);
  ship.sprt = sprite_create(nave01Tiles, nave01TilesLen, SpriteSize_64x32);

  bg = bgInit(0, BgType_Text4bpp, BgSize_T_256x256, 0, 1);

  dmaCopy(shipPal, SPRITE_PALETTE, shipPalLen);
  dmaCopy(tiro01Pal, SPRITE_PALETTE + 16, tiro01PalLen);
  dmaCopy(enemyPal, SPRITE_PALETTE + (16 * 2), enemyPalLen);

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
  // update method
  update_enemies();
  if (is_action_just_pressed(input, KEY_A)) {

    for (int id = 0; id < MAX_BULLETS; id++) {

      if (!bullets[id].is_active) {
        bullets[id].is_active = true;
        bullets[id].sprt = &bullet_sprite;

        Vec2 bullet_size = sprite_size_px(bullets[id].sprt);

        bullets[id].position.x =
            ship.position.x + (ship_size.x >> 1) - (bullet_size.x >> 1);
        bullets[id].position.y = ship.position.y - bullet_size.y;
        break;
      }
    }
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

  // update bullet
  update_bullet();
  scroll_y = (scroll_y - 1) & 255; // de 0 a 255, voltando sozinho
}
void render(void) {
  // render method
  consoleClear();
  sprites_reset();
  bgSetScroll(bg, 0, scroll_y);
  bgUpdate();

  draw_sprite(&ship.sprt, ship.position, 0);
  for (int id = 0; id < MAX_BULLETS; id++) {
    if (bullets[id].is_active) {
      draw_sprite(bullets[id].sprt, bullets[id].position, 1);
    }
  }

  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].is_active) {
      draw_sprite(enemies[i].sprt, enemies[i].position, 2);
    }
  }

  printf("Total Score: %d\n", score);

  if (game_over) {
    printf("GAME OVER!!\n");
  }
}

void reset_game() {
  game_over = false;
  score = 0;
  enemy_spawn_timer = 60;
  create_player_ship();
  reset_bullets();
  reset_enemies();
}

void create_player_ship() { ship.position = vec2_create(100, 168); };

void reset_enemies() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    enemies[i].is_active = false;
  }
}
void update_enemies() {
  enemy_spawn_timer--;
  Vec2 ship_size = sprite_size_px(&ship.sprt);

  if (enemy_spawn_timer <= 0) {

    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (!enemies[i].is_active) {
        enemies[i].is_active = true;
        Vec2 enemy_sprt_size = sprite_size_px(&enemy_sprt);
        int x = rand() % (SCREEN_WIDTH - enemy_sprt_size.x + 1);
        enemies[i].sprt = &enemy_sprt;
        enemies[i].position.x = x;
        enemies[i].position.y = -enemy_sprt_size.y;
        enemy_spawn_timer = 60;
        break;
      }
    }
  }

  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].is_active) {
      enemies[i].position.y += ENEMY_SPEED;

      if (enemies[i].position.y > SCREEN_HEIGHT) {
        enemies[i].is_active = false;
      }
    }
  }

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

void reset_bullets() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    bullets[i].is_active = false;
  }
}
void update_bullet() {
  for (int id = 0; id < MAX_BULLETS; id++) {

    if (bullets[id].is_active) {
      Vec2 bullet_sprt_size = sprite_size_px(bullets[id].sprt);
      bullets[id].position.y -= BULLET_SPEED;
      if (bullets[id].position.y < -bullet_sprt_size.y) {
        bullets[id].is_active = false;
      }
    }
  }

  // checks collision bullet with enemies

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

// Sprite Functions