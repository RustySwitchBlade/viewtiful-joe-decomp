#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800C49D4(void *);
void fn_800DD838(void *);

void fn_800CA2A4(void *effect)
{
    u8 *p = (u8 *)effect + 0x114;
    fn_800C49D4(effect);
    AT(u32, effect, 0xD0) |= 0x2000;
    AT(u32, effect, 0xD0) |= 0x20000;
    fn_800DD838(effect);
    AT(f32, effect, 0x78) = -1.5707963705062866f;
    AT(f32, effect, 0x5C) = 20.0f;
    AT(f32, effect, 0x70) = -2.0f;
    AT(f32, p, 4) = 480.0f;
    if ((AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000) == 0x02000000) {
        AT(u8, effect, 0xA4) = 4;
    } else {
        AT(u8, effect, 0xA4)++;
    }
}
