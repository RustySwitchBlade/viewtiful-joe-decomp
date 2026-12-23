#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_800BC790(void *thing)
{
    s32 step = AT(u8, thing, 0x92);
    switch ((u8)step) {
    case 0:
        AT(f32, thing, 0x7EC) = -60.0f;
        AT(u8, thing, 0x796) = 0;
        AT(f32, thing, 0xA4) = 0.0f;
        AT(u8, thing, 0x92) = step + 1;
    case 1:
        if (AT(f32, thing, 0x64) <= AT(f32, thing, 0x2D4) + 50.0f) {
            AT(u32, thing, 0x7A8) &= ~0x10;
            fn_800FE8C0(thing, 1, 0);
        }
        break;
    }
}
