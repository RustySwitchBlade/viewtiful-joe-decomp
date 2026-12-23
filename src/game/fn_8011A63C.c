#include "game.h"

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x90];
    f32 value90;
    u8 pad94[4];
    f32 value98;
    u8 pad9C[0xA8 - 0x9C];
    f32 redA8;
    f32 greenAC;
    f32 blueB0;
    u8 padB4[0x10C - 0xB4];
    u32 flags10C;
} Sprite;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);

/* The last constant of this function, 415.0f. It is defined in fn_8011A884.c, whose pool would be
   misaligned without it. */
extern const f32 lbl_80204A28 __attribute__((section(".rodata")));

/* Creates the ten sprites of a fixed screen layout; the argument chooses between sprites 0x333 and 0x334
   for the first one. */
void fn_8011A63C(s32 arg0)
{
    GameVec3 pos;
    Sprite *sprite;

    pos.x = 256.0f;
    pos.y = 224.0f;
    pos.z = 0.0f;
    if (arg0 != 0) {
        sprite = fn_800C5228(0x333, 0, &pos, 0x15);
    } else {
        sprite = fn_800C5228(0x334, 0, &pos, 0x15);
    }
    sprite->redA8 = sprite->greenAC = sprite->blueB0 = 128.0f;
    pos.x = 256.0f;
    pos.y = 224.0f;
    pos.z = 0.0f;
    sprite = fn_800C5228(0x1C3, 0, &pos, 0x11);
    sprite->value98 = sprite->value90 = 8.0f;
    sprite->flags10C = 0x1000500;
    pos.x = 126.0f;
    pos.y = 24.0f;
    pos.z = 0.0f;
    fn_800C5228(0x1A4, 0, &pos, 0x10);
    pos.x = 281.0f;
    pos.y = 24.0f;
    pos.z = 0.0f;
    fn_800C5228(0x35, 0, &pos, 0x10);
    pos.x = 288.0f;
    pos.y = 42.0f;
    pos.z = 0.0f;
    fn_800C5228(0x36, 0, &pos, 0xF);
    pos.x = 365.0f;
    pos.y = 26.0f;
    pos.z = 0.0f;
    fn_800C5228(0x37, 0, &pos, 0x10);
    pos.x = 382.0f;
    pos.y = 34.0f;
    pos.z = 0.0f;
    fn_800C5228(0x38, 0, &pos, 0xF);
    pos.x = 435.0f;
    pos.y = 26.0f;
    pos.z = 0.0f;
    fn_800C5228(0x39, 0, &pos, 0x10);
    pos.x = 478.0f;
    pos.y = 26.0f;
    pos.z = 0.0f;
    fn_800C5228(0x1D2, 0, &pos, 0xF);
    pos.x = 259.0f;
    pos.y = lbl_80204A28;
    pos.z = 0.0f;
    fn_800C5228(0x1A7, 0, &pos, 0x10);
}
