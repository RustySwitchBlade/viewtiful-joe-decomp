#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8015BD7C(s32 id)
{
    s16 i;
    for (i = 0; i < AT(u32, lbl_803381B0, 0x38); i++) {
        void *entry = AT(u8 *, lbl_803381B0, 0x4) + i * 0x1270;
        if ((AT(u32, entry, 0x8C) & 3) == 3 && AT(u8, entry, 0x94) == 0x5D && AT(u8, entry, 0x90) == 1 && AT(u8, entry, 0x91) == id) return entry;
    }
    return 0;
}
