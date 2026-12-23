#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800DA38C(void)
{
    void *game = lbl_803381B0;
    void *counters = (u8 *)game + 0xC20;
    if (AT(u32, game, 0xA80) & 0x800) return;
    if (AT(u32, game, 0xA70) & 0x08000000) return;
    AT(f32, game, 0xB8) -= 1.0f;
    AT(f32, game, 0xC54) -= 1.0f;
    AT(u32, counters, 0x2C)++;
    if (AT(u32, counters, 0x2C) > 29999) AT(u32, counters, 0x2C) = 30000;
}
