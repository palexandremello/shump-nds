#include "player.h"
#include <nave01.h>

static PlayerShip ship;

void player_init(void) {
  ship.sprt = sprite_create(nave01Tiles, nave01TilesLen, SpriteSize_64x32);
  dmaCopy(nave01Pal, SPRITE_PALETTE, nave01PalLen);
  player_reset();
}

void player_update(const InputState *input) {
  Vec2 ship_size = sprite_size_px(&ship.sprt);

  if (input->held & KEY_LEFT)
    ship.position.x -= PLAYER_SPEED;

  if (input->held & KEY_RIGHT)
    ship.position.x += PLAYER_SPEED;

  if (input->held & KEY_UP) {
    ship.position.y -= PLAYER_SPEED;
  }

  if (input->held & KEY_DOWN) {
    ship.position.y += PLAYER_SPEED;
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
}

void player_reset(void) { ship.position = vec2_create(100, 168); }

void player_draw() { draw_sprite(&ship.sprt, ship.position, 0); }

PlayerShip *player_get(void) { return &ship; }