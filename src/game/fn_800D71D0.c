#include "game.h"

/* The object fn_800C5228 returns; only the fields set here are named. */
typedef struct {
    u8 pad0[0xCA];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
} Sprite;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_800C52FC(Sprite *, u32, s32, s32, s32, f32, f32, f32, f32);

/* Places the two digits of value (sprites 0x7F + digit), 24 units apart from x, y. When b is not 0 a zero first
   digit is left out, but still takes up its place. */
void fn_800D71D0(s32 x, s32 y, s32 a, s32 value, s32 b, f32 scale)
{
    GameVec3 pos;
    Sprite *sprite;
    s16 column;
    s16 i;
    u8 tens;
    u8 ones;

    tens = value / 10;
    ones = value % 10;
    column = 0;
    for (i = 0; i <= 1; i++) {
        pos.x = x + column * 24.0f;
        pos.y = y;
        pos.z = 0.0f;
        switch (i) {
        case 0:
            column++;
            value = tens;
            if (b != 0 && tens == 0) {
                continue;
            }
            break;
        case 1:
            column++;
            value = ones;
            break;
        }
        if (value < 0) {
            value = 0;
        }
        if (value > 9) {
            value = 9;
        }
        sprite = fn_800C5228(value + 0x7F, 0x22, &pos, 3);
        if (sprite != NULL) {
            sprite->flagsD0 |= 0x20;
            sprite->valueCA = a;
            fn_800C52FC(sprite, 0, 0xFE, 0x10, 0, 1.0f, scale * 0.5f, 0.0f, 0.0f);
        }
    }
}
