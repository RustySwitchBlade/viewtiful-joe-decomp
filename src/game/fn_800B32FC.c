#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80129D10(s32, s32);
void *fn_800C503C(s32, s32, s32, s32);

void fn_800B32FC(void *thing, void (*callback)(void *, s32), u16 duration, u32 limit)
{
    void *effect;
    u32 busy;
    if (AT(u32, lbl_803381B0, 0xA70) & 0x08000000) return;
    if (limit > AT(u16, thing, 0x1054)) return;
    busy = AT(u32, lbl_803381B0, 0xAA4) & 0x08000000;
    if (busy) return;
    callback(thing, 0x34F);
    AT(u16, thing, 0x1050) = duration;
    AT(u16, thing, 0x1054) = busy;
    AT(u8, thing, 0x1041) = 1;
    fn_80129D10(0, 0x3F);
    effect = fn_800C503C(0x34E, 0, AT(s32, thing, 0x84), 0);
    if (effect == 0) return;
    AT(u32, effect, 0x10C) = 0x01040100;
    AT(f32, effect, 0x98) = AT(f32, thing, 0x80) * 3.0f;
}
