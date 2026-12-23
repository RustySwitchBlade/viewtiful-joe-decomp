#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80118274(s32 index, void *address)
{
    s32 *table = AT(s32 *, lbl_803381B0, 0xA5C);
    table[index & ~1] = (u8 *)address - (u8 *)table;
}
