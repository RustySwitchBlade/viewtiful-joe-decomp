#include "game.h"
f64 fn_801B5398(f64);
extern void *lbl_80338248;

/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u8 pad0[0xc4];
    u8 *texels;
    u8 padC8[0xcc - 0xc8];
    u8 size;
    u8 padCD[0x104 - 0xcd];
    s16 angle104;
    s16 angle106;
    u8 pad108[0xa1a0 - 0x108];
    u8 texelData[1];
} State;
#define ST ((State *)lbl_80338248)

/* Fills a 16 by 16 texture of two bytes per texel; all texels of a row are the same. Each
   byte is 128 plus 4 times the sine of an angle that grows by 22 degrees (360 / 16) from row
   to row. The two bytes have their own start angles, which grow by 1 and by 2 on each call. */
void fn_801AF274(void)
{
    s32 x, y;

    ST->angle104 += 1;
    ST->angle106 += 2;
    if (ST->angle104 >= 360) ST->angle104 -= 360;
    if (ST->angle106 >= 360) ST->angle106 -= 360;
    ST->texels = ST->texelData;
    ST->size = 16;
    for (y = 0; y < ST->size; y++) {
        s16 angle1, angle2;
        u8 first, second;

        angle1 = ST->angle104 + y * (360 / ST->size);
        if (angle1 >= 360) angle1 -= 360;
        first = fn_801B5398((f32)angle1 * 3.1415927f / 180.0f) * 4.0 + 128.0;
        angle2 = ST->angle106 + y * (360 / ST->size);
        if (angle2 >= 360) angle2 -= 360;
        second = fn_801B5398((f32)angle2 * 3.1415927f / 180.0f) * 4.0 + 128.0;
        for (x = 0; x < ST->size; x++) {
            /* The texture is stored in blocks of 4 by 4 texels, two bytes each. */
            s32 column = x % 4 + x / 4 * 16;
            s32 row = y / 4 * 4;
            s32 offset = (column + y % 4 * 4 + row * ST->size) * 2;
            /* Matching aid: added as integers, to keep the offset as the store's first operand. */
            *(u8 *)(offset + (s32)ST->texels) = first;
            ST->texels[offset + 1] = second;
        }
    }
}
