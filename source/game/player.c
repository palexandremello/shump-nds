#include "game/player.h"
#include <nave01.h>

static PlayerShip ship;

static bool is_diagonal = false;
static bool debug = true;
static Vec2 pos_fx;

static int dx = 0;
static int dy = 0;
int speed = 0;

void player_init(void) {
  ship.sprt = sprite_create(nave01Tiles, nave01TilesLen, SpriteSize_64x32);
  ship.hitbox = hitbox_create(26, 8, 13, 16);
  dmaCopy(nave01Pal, SPRITE_PALETTE, nave01PalLen);
  player_reset();
}

void player_update(const InputState *input) {
  Vec2 ship_size = sprite_size_px(&ship.sprt);
  int max_x = (SCREEN_WIDTH - ship_size.x) << 12;
  int max_y = (SCREEN_HEIGHT - ship_size.y) << 12;

  dx = 0;
  dy = 0;

  // Check which direction is going

  if (input->held & KEY_LEFT)
    dx -= 1;

  if (input->held & KEY_RIGHT)
    dx += 1;

  if (input->held & KEY_UP)
    dy -= 1;

  if (input->held & KEY_DOWN)
    dy += 1;

  Vec2 dir = vec2_create(dx, dy);
  is_diagonal = (dx != 0) && (dy != 0);

  // choose which velocity will be apply
  int speed = is_diagonal ? PLAYER_SPEED * 2896 : PLAYER_SPEED << 12;
  // Apply Movement on pos_fx vector
  Vec2 vel = vec2_scale(dir, speed);
  pos_fx = vec2_add(pos_fx, vel);

  // Clamp pos fx results

  if (pos_fx.y < 0) {
    pos_fx.y = 0;
  }

  if (pos_fx.y > max_y) {
    pos_fx.y = max_y;
  }

  if (pos_fx.x < 0) {
    pos_fx.x = 0;
  }

  if (pos_fx.x > max_x) {
    pos_fx.x = max_x;
  }

  ship.position.x = pos_fx.x >> 12;
  ship.position.y = pos_fx.y >> 12;
}

void player_reset(void) {
  // Reset ship object to a fixed point on screen
  ship.position = vec2_create(100, 168);
  pos_fx = vec2_create(100 << 12, 168 << 12);
}

void player_draw(void) {
  // call draw sprite function to draw sprt for ship object
  draw_sprite(&ship.sprt, ship.position, 0);

  if (debug) {
    printf("dx = %d\n", dx);
    printf("dy = %d\n", dy);
    printf("is_diagonal: %d\n", is_diagonal);
  }
}

PlayerShip *player_get(void) { return &ship; }