#include "bullets.h"
#include <tiro01.h>

static Sprite bullet_sprite;
static Bullet bullets[MAX_BULLETS];
static Hitbox bullet_hitbox;

Bullet *bullets_get(void) { return bullets; }

void bullets_init() {
  bullet_sprite = sprite_create(tiro01Tiles, tiro01TilesLen, SpriteSize_8x16);
  dmaCopy(tiro01Pal, SPRITE_PALETTE + 16, tiro01PalLen);
  bullet_hitbox = hitbox_create(0, 0, 8, 16);
}

void bullets_fire(Vec2 origin) {
  for (int id = 0; id < MAX_BULLETS; id++) {

    if (!bullets[id].is_active) {
      bullets[id].is_active = true;
      bullets[id].sprt = &bullet_sprite;
      bullets[id].hitbox = bullet_hitbox;

      Vec2 bullet_size = sprite_size_px(bullets[id].sprt);

      bullets[id].position.x = origin.x - (bullet_size.x >> 1);
      bullets[id].position.y = origin.y - bullet_size.y;

      break;
    }
  }
}

void bullets_draw() {
  for (int id = 0; id < MAX_BULLETS; id++) {
    if (bullets[id].is_active) {
      draw_sprite(bullets[id].sprt, bullets[id].position, 1);
    }
  }
}

void bullets_reset() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    bullets[i].is_active = false;
  }
}
void bullets_update() {

  // Update about bullet
  for (int id = 0; id < MAX_BULLETS; id++) {

    if (bullets[id].is_active) {
      Vec2 bullet_sprt_size = sprite_size_px(bullets[id].sprt);
      bullets[id].position.y -= BULLET_SPEED;
      if (bullets[id].position.y < -bullet_sprt_size.y) {
        bullets[id].is_active = false;
      }
    }
  }
}
