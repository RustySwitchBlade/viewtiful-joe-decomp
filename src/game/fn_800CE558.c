#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800C5758(void *);
void fn_8019CAC0(void *);
void fn_800CE620(void *);
void fn_800CE760(void *);
void fn_800CE824(void *);

void fn_800CE558(void *effect)
{
    void (*steps[3])(void *) = { fn_800CE620, fn_800CE760, fn_800CE824 };
    if (AT(u8, effect, 0xA4) == 0) {
        AT(u32, effect, 0x22C) |= 0x40000;
        AT(u32, effect, 0xD0) |= 8;
    }
    fn_800C5758(effect);
    steps[AT(u8, effect, 0xA5)](effect);
    if (AT(u32, lbl_803381B0, 0xA8C) & 0x800000) {
        AT(f32, effect, 0x58) = -30.0f;
        if (AT(f32, effect, 0x40) < -600.0f) fn_8019CAC0(effect);
    }
}
