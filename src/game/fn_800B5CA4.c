#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_800B5CA4(void *thing)
{
    AT(u32, thing, 0x8C) &= 0xFFFF68FF;
    AT(u32, thing, 0x8C) &= 0xFFFBFFFB;
    AT(u32, thing, 0x8C) |= 0x100000;
    AT(f32, thing, 0x2E8) = 100.0f;
    fn_800FE8C0(thing, 1, 0);
}
