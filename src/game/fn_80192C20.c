#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80192A6C(void);

s32 fn_80192C20(s32 mode)
{
    s32 normal[4] = { 0, 1, 2, 1 };
    s32 other[4] = { 0, 1, 2, 1 };
    s32 stage64[4] = { 0, 1, 2, 1 };
    if (mode == 0) {
        if ((AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000) == 0x06040000) return stage64[fn_80192A6C()];
        return normal[fn_80192A6C()];
    }
    return other[fn_80192A6C()];
}
