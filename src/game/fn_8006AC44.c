#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_8006AC44(void *thing)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    switch (AT(u8, thing, 0x92)) {
    case 0:
        AT(u8, thing, 0x92)++;
        AT(f32, thing, 0xA4) = 480.0f;
    case 1:
        AT(f32, thing, 0xA4) -= step;
        if (AT(f32, thing, 0xA4) <= 0.0f) fn_800FE8C0(thing, 3, 0);
        break;
    }
}
