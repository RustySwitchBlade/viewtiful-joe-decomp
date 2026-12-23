#include "game.h"

#define PI 3.1415927f
#define TWO_PI 6.2831855f

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x40];
    f32 x;
    f32 y;
    u8 pad48[0x98 - 0x48];
    f32 value98;
    u8 pad9C[0x222 - 0x9C];
    u16 value222;
} Sprite;

extern f32 lbl_80337828;
f32 cosf(f32);

/* Sets value98 of a label's 15 sprites, to 1.5 times the given value for those whose value222 is
   0x34C. Its callers pass 0 as the second argument, which isn't read. */
void fn_8011B354(Sprite **sprites, s32 unused, f32 value)
{
    s32 i;

    for (i = 0; i < 15; i++) {
        Sprite *sprite = sprites[i];
        f32 scaled = value;

        if (sprite == NULL) {
            continue;
        }
        if (sprite->value222 == 0x34C) {
            scaled *= 1.5f;
        }
        sprite->value98 = scaled;
    }
}

/* Moves a label's 15 sprites. Mode 0 advances the angle lbl_80337828 and, like any mode but 1 and 2, puts
   the sprites on a cosine wave around the height `position`; mode 1 puts them at that height; mode 2 moves
   them sideways so that the first one is at x = `position`. */
void fn_8011B394(Sprite **sprites, s32 mode, f32 position)
{
    f32 left = -999.0f;
    s32 i;

    if (mode == 0) {
        lbl_80337828 -= 0.08726646f;
        while (lbl_80337828 >= PI) {
            lbl_80337828 -= TWO_PI;
        }
        while (lbl_80337828 <= -PI) {
            lbl_80337828 += TWO_PI;
        }
    }
    for (i = 0; i < 15; i++) {
        Sprite *sprite = sprites[i];

        if (sprite == NULL) {
            continue;
        }
        switch (mode) {
        case 0:
        default:
            sprite->y = position + cosf(lbl_80337828 + i * 0.5235988f) * 10.0f;
            break;
        case 1:
            sprite->y = position;
            break;
        case 2:
            if (left == -999.0f) {
                left = sprite->x;
            }
            sprite->x = sprite->x - left + position;
            break;
        }
    }
}
