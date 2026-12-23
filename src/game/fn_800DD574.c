#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800DDBAC(s32, s32, u8 **, s16 *);

void fn_800DD574(s32 kind, s32 which)
{
    s16 count;
    u8 *entries;
    u8 *entry;
    fn_800DDBAC(kind, which, &entries, &count);
    for (entry = entries; entry < entries + count * 0x60; entry += 0x60) {
        if (AT(u32, entry, 0) & 1) AT(GameVec3, entry, 0x4C) = AT(GameVec3, entry, 0x40);
    }
}
