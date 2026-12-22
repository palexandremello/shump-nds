#include "game/game.h"
#include "engine/collision.h"
#include "game/bullets.h"
#include "game/enemies.h"
#include "game/player.h"
#include <darkPurple.h>

#include <stdbool.h>

static int score = 0;
static int bg = 0;
static int scroll_y = 0;
static bool game_over = false;

static void reset_game(void) {
  game_over = false;
  score = 0;
  player_reset();
  bullets_reset();
  enemies_reset();
}

static void check_bullet_hits(void) {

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

static void check_ship_hits(void) {
  Enemy *enemies = enemies_get();
  PlayerShip *ship = player_get();
  Vec2 ship_size = sprite_size_px(&ship->sprt);
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].is_active) {

      Vec2 enemy_sprt_size = sprite_size_px(enemies[i].sprt);
      bool is_collided = is_colliding_aabb(enemies[i].position, enemy_sprt_size,
                                           ship->position, ship_size);

      if (is_collided) {
        enemies[i].is_active = false;
        game_over = true;
        break;
      }
    }
  }
}

void game_init(void) {
  oamInit(&oamMain, SpriteMapping_1D_32, false);
  enemies_init();
  bullets_init();
  player_init();

  bg = bgInit(0, BgType_Text4bpp, BgSize_T_256x256, 0, 1);

  dmaCopy(darkPurpleTiles, bgGetGfxPtr(bg), darkPurpleTilesLen);
  dmaCopy(darkPurpleMap, bgGetMapPtr(bg), darkPurpleMapLen);
  dmaCopy(darkPurplePal, BG_PALETTE, darkPurplePalLen);

  consoleDemoInit();
}
void game_update(const InputState *input) {
  // check game over

  if (game_over) {
    if (is_action_just_pressed(input, KEY_START)) {
      reset_game();
    }
    return;
  }

  if (is_action_just_pressed(input, KEY_A)) {
    PlayerShip *ship = player_get();
    Vec2 ship_size = sprite_size_px(&ship->sprt);
    Vec2 origin =
        vec2_create(ship->position.x + (ship_size.x >> 1), ship->position.y);

    bullets_fire(origin);
  }

  // mover
  player_update(input);
  bullets_update();
  enemies_update();

  // colisões
  check_bullet_hits();
  check_ship_hits();

  scroll_y = (scroll_y - 1) & 255; // de 0 a 255, voltando sozinho
}

void game_render(void) {
  // render method
  consoleClear();
  sprites_reset();
  bgSetScroll(bg, 0, scroll_y);
  bgUpdate();

  player_draw();
  bullets_draw();
  enemies_draw();

  printf("Total Score: %d\n", score);

  if (game_over) {
    printf("GAME OVER!!\n");
  }
}
