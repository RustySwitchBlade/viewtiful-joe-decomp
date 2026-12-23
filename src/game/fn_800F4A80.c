#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_800F4A80(s32 id, s32 slot)
{
    s16 i;
    for (i = 0; i < AT(u32, lbl_803381B0, 0x3C); i++) {
        void *entry = AT(u8 *, lbl_803381B0, 0x8) + i * 0xA88;
        if ((AT(u32, entry, 0x8C) & 1) && AT(u8, entry, 0x94) == id && AT(s8, entry, 0x798) == slot) return entry;
    }
    return 0;
}
