#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))


void fn_800F04D4(void *thing)
{
    u8 *base = (u8 *)&lbl_802C6280;
    void *child = AT(void *, thing, 0x808);
    u8 *sub = base + 0x584;
    if (AT(u8, thing, 0x95) != 1) return;
    if (child == 0) return;
    if ((AT(u32, child, 0x8C) & 1) && AT(u8, child, 0x94) == 0x20) {
        f32 height = AT(f32, thing, 0x68) + AT(f32, child, 0x18C) + AT(f32, sub, 0x1C);
        if (AT(f32, base, 0x68) < height) {
            AT(f32, base, 0x68) = height;
            AT(f32, base, 0x264) = height;
        }
    } else {
        AT(u8, thing, 0x95) = 0;
    }
}
