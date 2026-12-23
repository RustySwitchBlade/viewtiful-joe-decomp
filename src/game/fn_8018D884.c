#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_8018D884(void *thing)
{
    if (!(AT(u32, thing, 0x178) & 0x10000)) {
        if (AT(u32, lbl_803381B0, 0xA70) & 0x08000000) return 1;
        if (AT(u8, thing, 0x90) == 6) return 1;
    }
    return 0;
}
