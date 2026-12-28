#include "boss.h"
#include "engine/collision.h"
#include "engine/sprite.h"
#include "nds/arm9/sprite.h"
#include "nds/arm9/video.h"
#include <axlboss.h>
static Sprite boss_sprt;
static Enemy boss;

static Hitbox boss_hitbox;

void boss_init() {
    boss_sprt = sprite_create(axlbossTiles, axlbossTilesLen, SpriteSize_64x32);
    dmaCopy(axlbossPal, SPRITE_PALETTE + (16 * 3), axlbossPalLen);
    boss_hitbox = hitbox_create(0, 8, 32, 32);

    boss.sprt = &boss_sprt;
    boss.hitbox = boss_hitbox;

}

void boss_update() {
    boss.position.x = 50;
    boss.position.y = 50;
}

void boss_draw() {
    draw_sprite(boss.sprt, boss.position, 3);
}

void boss_reset() {
    // do nothing
}

Enemy *boss_get(void) {
    return &boss;
}