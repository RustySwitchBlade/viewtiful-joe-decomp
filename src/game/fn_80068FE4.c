#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_80068FE4(void *thing)
{
    if (!(AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000)) {
        if (AT(f32, thing, 0x68) <= 22102.0f) return 1;
        if (AT(f32, thing, 0x68) >= 27553.0f) return 1;
    }
    return 0;
}
