#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800E259C(void *);

void fn_800E24E4(s32 kind)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        u8 *slot = (u8 *)lbl_803381B0 + 0x5234C + i * 0x24;
        u16 flags = AT(u16, slot, 0x18);
        if (flags & 1) {
            s32 hit = 0;
            if (kind == 0) hit = (AT(u32, slot, 0x18) & 0x00C00000) == 0;
            if (kind == 1 && (flags & 0x40)) hit = 1;
            if (kind == 2 && (AT(u16, slot, 0x18) & 0x80)) hit = 1;
            if (hit) fn_800E259C(slot);
        }
    }
}
