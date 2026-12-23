#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80192A6C(void);

u32 fn_80192AA0(s32 mode)
{
    u32 normal[4] = {0x84, 0x84, 0xDE, 0x84};
    u32 other[4] = {0xE8, 0xE6, 0xE7, 0xE6};
    u32 stage[4] = {0xE2, 0xE2, 0xE3, 0xE2};
    if (mode == 0) {
        if ((AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000) == 0x06040000) {
            return stage[fn_80192A6C()];
        }
        return normal[fn_80192A6C()];
    }
    return other[fn_80192A6C()];
}
