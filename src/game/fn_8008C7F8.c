#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_8021BDC4[];
void fn_800DD9A0(void *, void *);
void fn_801A8D30(void *, f32);
void fn_800FE8C0(void *, s32, s32);

void fn_8008C7F8(void *thing)
{
    AT(f32, thing, 0x2E8) = 10000.0f;
    AT(u32, thing, 0x8C) = (AT(u32, thing, 0x8C) & ~0x700) | 0x10;
    fn_800DD9A0(thing, lbl_8021BDC4);
    fn_801A8D30(thing, 1.600000023841858f);
    AT(f32, thing, 0x7C4) = 1.0f;
    AT(f32, thing, 0x7C8) = 1.0f;
    AT(f32, thing, 0x7CC) = 1.0f;
    AT(f32, thing, 0x78) = 0.30000001192092896f;
    AT(f32, thing, 0x7C) = 0.30000001192092896f;
    AT(f32, thing, 0x80) = 0.30000001192092896f;
    AT(f32, thing, 0xB0) = 180.0f;
    AT(u16, thing, 0xFAC) = 4000;
    AT(f32, thing, 0x70) = 0.0f;
    AT(f32, thing, 0x9D4) = 360.0f;
    fn_800FE8C0(thing, 1, 1);
}
