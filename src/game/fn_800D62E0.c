#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void memset();
s32 fn_80192A6C(void);

s32 fn_800D62E0(s32 kind, s32 count)
{
    u8 *g;
    u8 *work = (u8 *)lbl_803381B0 + 0xC20;

    memset(work, 0, 0x30);
    AT(s16, work, 0x1E) = kind;
    AT(s16, work, 0x20) = count;
    if (AT(u8, lbl_803381B0, 0xF1) == 3) {
        AT(s16, work, 0x20) = AT(s16, work, 0x20) * 1.5f;
    }
    if (fn_80192A6C() == 1) {
        AT(s16, work, 0x20) = AT(s16, work, 0x20) * 1.5f;
    }
    g = (u8 *)lbl_803381B0;
    AT(u32, work, 0x2C) = 0;
    AT(u32, work, 0x24) = AT(u32, g, 0xF8);
    AT(u8, work, 0x15) = AT(u8, g, 0xAF4);
    AT(u32, work, 0x8) = 0;
    return 0;
}
