#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80154844(void)
{
    s16 count = 0;
    s16 i;
    for (i = 0; i < AT(u32, lbl_803381B0, 0x38); i++) {
        void *entry = AT(u8 *, lbl_803381B0, 0x4) + i * 0x1270;
        if (AT(u32, entry, 0x8C) & 1) {
            s32 kind = AT(u8, entry, 0x94);
            if (kind != 0xC5 && kind != 0x55 && kind != 0xBC && kind != 0x2D && kind != 0x54) count++;
        }
    }
    return count;
}
