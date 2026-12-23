#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_801A7E7C(void *, s32, s32, s32, s32, s32);
void PSMTXTrans(void *, f32, f32, f32);

void fn_800F1C80(void *thing)
{
    fn_801A7E7C(thing, 0x10, 2, 4, 0x18, 0x10);
    AT(u32, thing, 0x178) |= 0x10;
    AT(u32, thing, 0x8C) |= 0x40;
    AT(f32, thing, 0xA4) += 0.003000000026077032f;
    if (AT(f32, thing, 0xA4) > 1.0f) AT(f32, thing, 0xA4) = 0.0f;
    PSMTXTrans((u8 *)thing + 0x27C, -AT(f32, thing, 0xA4), 0.0f, 1.0f);
}
