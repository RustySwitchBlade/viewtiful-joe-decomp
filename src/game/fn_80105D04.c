#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern s32 lbl_8026E954[];
void fn_800FE8C0(u8 *, int, int);

s32 fn_80105D04(u8 *obj)
{
    Game *g = lbl_803381B0;
    f32 dt = g->value52484;

    if (g->flagsAA4 & 0x8000000) {
        return 0;
    }
    if ((AT(u32, g, 0xF4) & 8) && !(g->flagsA70 & 0x8000000) && AT(u8, obj, 0x10E4) && AT(s16, g, 0xFC) > 0
        && (lbl_8026E954[0] & 0x800) && AT(u8, obj, 0x91) != 0x11 && AT(u8, obj, 0x91) != 0x13) {
        if ((AT(f32, obj, 0x1104) += dt) > 30.0f) {
            fn_800FE8C0(obj, 1, 0x11);
            return 1;
        }
        return 0;
    }
    AT(f32, obj, 0x1104) = 0.0f;
    return 0;
}
