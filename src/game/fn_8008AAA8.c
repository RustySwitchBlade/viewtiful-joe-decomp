#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

extern f32 lbl_8033813C;
void fn_800F947C(s32, V3 *, s32);
void fn_800FE8C0(u8 *, s32, s32);

void fn_8008AAA8(u8 *obj)
{
    int state = AT(u8, obj, 0x92);
    u8 *child = AT(u8 *, obj, 0x1060);
    V3 v;

    switch ((u8)state) {
    case 0:
        AT(u8, obj, 0x92) = state + 1;
        AT(f32, obj, 0xA8) = AT(f32, obj, 0xA4) = 0.0f;
        break;
    case 1:
        AT(f32, obj, 0xA8) += lbl_8033813C;
        if ((s32)AT(f32, obj, 0xA8) % 10 <= 4) {
            AT(u32, child, 0x17C) |= 0x4000000;
        } else {
            AT(u32, child, 0x17C) &= ~0x4000000;
        }
        if ((AT(f32, obj, 0xA4) += lbl_8033813C) > 30.0f) {
            v.x = AT(f32, obj, 0x60);
            v.y = AT(f32, obj, 0x64) + 300.0f;
            v.z = AT(f32, obj, 0x68);
            fn_800F947C(0, &v, 0);
            fn_800FE8C0(obj, 1, 0);
        }
        break;
    }
}
