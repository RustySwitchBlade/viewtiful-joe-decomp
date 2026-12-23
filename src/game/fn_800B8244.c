#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800A3E34(void *, s32, s32, s32, s32, s32);

void fn_800B8244(void *thing)
{
    fn_800A3E34(thing, 30000, 1, 0, 0, 0);
    AT(u32, thing, 0x8C) &= ~0x700;
    AT(u32, thing, 0x8C) &= ~0x3000;
    AT(u32, thing, 0x8C) |= 0x10110000;
    AT(GameVec3, thing, 0x7AC) = AT(GameVec3, thing, 0x60);
    AT(u8, thing, 0x90)++;
}
