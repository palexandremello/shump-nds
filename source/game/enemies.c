#include "enemies.h"
#include <enemy.h>
#include <stdlib.h>

static Sprite enemy_sprt;
static Enemy enemies[MAX_ENEMIES];

static int enemy_spawn_timer = 60;
static Hitbox enemy_hitbox;
void enemies_init() {
  enemy_sprt = sprite_create(enemyTiles, enemyTilesLen, SpriteSize_32x32);
  dmaCopy(enemyPal, SPRITE_PALETTE + (16 * 2), enemyPalLen);
  // enemy_hitbox = hitbox_create(0, 0, 32, 32);
  enemy_hitbox = hitbox_create(0, 8, 32, 14);
}

void enemies_update() {
  enemy_spawn_timer--;

  if (enemy_spawn_timer <= 0) {

    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (!enemies[i].is_active) {
        enemies[i].is_active = true;
        Vec2 enemy_sprt_size = sprite_size_px(&enemy_sprt);
        enemies[i].hitbox = enemy_hitbox;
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
}

void enemies_draw() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].is_active) {
      draw_sprite(enemies[i].sprt, enemies[i].position, 2);
    }
  }
}

void enemies_reset() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    enemies[i].is_active = false;
  }

  enemy_spawn_timer = 60;
}
Enemy *enemies_get(void) { return enemies; }