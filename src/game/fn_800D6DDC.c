#include "game.h"

/* The object fn_800C5228 returns; only the fields set here are named. */
typedef struct {
    u8 pad0[0xCA];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0x22C - 0xD4];
    u32 flags22C;
} Sprite;

Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_800C52FC(Sprite *, u32, s32, s32, s32, f32, f32, f32, f32);

/* Places one sprite (0x7F + digit) per digit of value, 24 units apart from x, y, capped at 99999 and with
   leading zeros left out; a negative value also gets sprite 0x76 one place to the left. When b is 0x80 a
   zero first digit still takes up its place. */
void fn_800D6DDC(s32 x, s32 y, s32 a, f32 scale, s32 value, s32 b) {
    GameVec3 pos;
    Sprite *sprite;
    s32 negative;
    s16 column;
    s16 i;
    u8 digit0;
    u8 digit1;
    u8 digit2;
    u8 digit3;
    u8 digit4;

    if (value < 0) {
        value = -value;
        negative = 1;
    } else {
        negative = 0;
    }
    if (value > 99999) {
        value = 99999;
    }
    digit0 = value / 10000;
    value %= 10000;
    digit1 = value / 1000;
    value %= 1000;
    digit2 = value / 100;
    value %= 100;
    digit3 = value / 10;
    digit4 = value % 10;
    value = digit2; /* overwritten by every case of the loop below, but the original has the copy */
    column = -1;
    if (negative) {
        pos.x = x + column * 24.0f;
        pos.y = y;
        pos.z = 0.0f;
        sprite = fn_800C5228(0x76, 0x22, &pos, 3);
        if (sprite != NULL) {
            sprite->flags22C |= 0x40000;
            sprite->flagsD0 |= 0x20;
            sprite->valueCA = a;
            fn_800C52FC(sprite, 0, 0xFE, 0x10, 0, 1.0f, scale * 0.5f, 0.0f, 0.0f);
        }
    }
    column = 0;
    for (i = 0; i <= 4; i++) {
        pos.x = x + column * 24.0f;
        pos.y = y;
        pos.z = 0.0f;
        switch (i) {
        case 0:
            value = digit0;
            if (value == 0) {
                if (b == 0x80) {
                    column++;
                }
                continue;
            }
            column++;
            break;
        case 1:
            value = digit1;
            if (digit0 == 0 && digit1 == 0) {
                continue;
            }
            column++;
            break;
        case 2:
            value = digit2;
            if (digit0 == 0 && digit1 == 0 && digit2 == 0) {
                continue;
            }
            column++;
            break;
        case 3:
            value = digit3;
            if (digit0 == 0 && digit1 == 0 && digit2 == 0 && digit3 == 0) {
                continue;
            }
            column++;
            break;
        case 4:
            value = digit4;
            column++;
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
            sprite->flags22C |= 0x40000;
            sprite->flagsD0 |= 0x20;
            sprite->valueCA = a;
            fn_800C52FC(sprite, 0, 0xFE, 0x10, 0, 1.0f, scale * 0.5f, 0.0f, 0.0f);
        }
    }
}
