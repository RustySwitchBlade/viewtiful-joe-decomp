#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_80101DDC(void *thing)
{
    AT(u32, thing, 0x7E8) = 0x10000100;
    if (AT(f32, thing, 0x2EC) <= 1.1920928955078125e-07f) AT(u32, thing, 0x7E8) = 0x12000100;
    else AT(u32, thing, 0x7E8) = 0x11000100;
    AT(u8, thing, 0x7E7) = 1;
    AT(f32, thing, 0x7EC) = 10.0f;
    fn_800FE8C0(thing, 1, 6);
}
