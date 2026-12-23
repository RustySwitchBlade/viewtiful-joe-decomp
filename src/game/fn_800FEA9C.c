#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800FEA9C(u8 *item)
{
    u8 result = item[0];

    if (result >= 0x15 && result <= 0x48) {
        if ((u32)(result - 0x15) >= 0x20) {
            u8 *g = (u8 *)lbl_803381B0;
            u32 bit = 1 << (result - 0x35);
            u32 flags = AT(u32, g, 0xA6C);

            if (flags & bit) {
                result = 4;
                if ((AT(u32, g, 0xC8C) & 0xFFFF0000) == 0x02000000) {
                    result = 1;
                }
                return result;
            }
            result = 8;
            if ((AT(u32, g, 0xC8C) & 0xFFFF0000) == 0x02000000) {
                result = 9;
            }
            AT(u32, g, 0xA6C) = flags | bit;
            return result;
        } else {
            u8 *g = (u8 *)lbl_803381B0;
            u32 bit = 1 << (result - 0x15);

            result = 4;
            if (!(AT(u32, g, 0xA68) & bit)) {
                AT(u32, g, 0xA68) |= bit;
                result = 8;
            }
            return result;
        }
    }
    if (result >= 0x49 && result <= 0x50) {
        u8 *g = (u8 *)lbl_803381B0;
        u32 bit = 1 << (result - 0x35);

        result = 0;
        if (!(AT(u32, g, 0xA6C) & bit)) {
            AT(u32, g, 0xA6C) |= bit;
            result = 9;
        }
        return result;
    }
    if (result >= 0x51 && result <= 0x54) {
        u8 *g = (u8 *)lbl_803381B0;
        u32 bit = 1 << (result - 0x35);

        result = 1;
        if (!(AT(u32, g, 0xA6C) & bit)) {
            AT(u32, g, 0xA6C) |= bit;
            result = 10;
        }
        return result;
    }
    return result;
}
