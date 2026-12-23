#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

s32 fn_800ADC24(void *thing)
{
    if (AT(u32, lbl_803381B0, 0xA70) & 0x8000) {
        fn_800FE8C0(thing, 1, 0);
        return 1;
    }
    if (AT(u32, thing, 0x178) & 0x100) {
        fn_800FE8C0(thing, 1, 0x10);
        return 1;
    }
    return 0;
}
