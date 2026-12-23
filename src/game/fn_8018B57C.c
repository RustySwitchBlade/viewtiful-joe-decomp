#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8010F614(u8 *, s32, s32, s32);

s32 fn_8018B57C(u8 *obj)
{
    u8 on;

    if (AT(u8, obj, 0x94) == 4) {
        return 0;
    }
    if (AT(s16, lbl_803381B0, 0xE0) > 499 && AT(u8, obj, 0x10E4) == 0) {
        on = 1;
        AT(u8, obj, 0x10E4) = on;
        if (AT(u8, obj, 0x95) != 2) {
            fn_8010F614(obj, 0, 0, 0);
        }
        lbl_803381B0->flagsA98 &= ~0x8000;
        AT(u8, obj, 0x10E9) = on;
        return 1;
    }
    if (AT(s16, lbl_803381B0, 0xE0) <= 0 && AT(u8, obj, 0x10E4) != 0) {
        on = 0;
        AT(u8, obj, 0x10E4) = on;
        if (AT(u8, obj, 0x95) != 2) {
            fn_8010F614(obj, 0, 0, 0);
        }
        lbl_803381B0->flagsA98 |= 0x8000;
        AT(u8, obj, 0x10E9) = on;
        return 1;
    }
    return 0;
}
