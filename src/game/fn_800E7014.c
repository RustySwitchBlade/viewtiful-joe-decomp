#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800E7080(void *);

void fn_800E7014(void)
{
    s16 i;
    for (i = 0; i < AT(u32, lbl_803381B0, 0x34); i++) {
        void *entry = AT(u8 *, lbl_803381B0, 0) + i * 0xFA8;
        if (AT(u32, entry, 0x8C) & 1) fn_800E7080(entry);
    }
}
