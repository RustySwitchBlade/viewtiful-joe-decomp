#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800A270C(u8 *, s32);
void fn_800FE8C0(u8 *, s32, s32);

void fn_80075644(u8 *obj)
{
    u8 *sub = obj + 0x5E8;
    u8 *p;

    if (AT(s16, sub, 0x102) == 0) {
        return;
    }
    p = AT(u8 *, sub, 0xC0);
    if (!(AT(u32, p, 0x38) & 0x200)) {
        AT(s16, obj, 0xA0) = 1;
        AT(u32, obj, 0x8C) |= 0x3000;
    }
    if (AT(u8, obj, 0x94) == 0x39) {
        fn_800A270C(obj, 100);
    } else {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            goto stop;
        }
        fn_800A270C(obj, 100);
    }
    if (AT(s16, obj, 0xFAC) <= 0 || (lbl_803381B0->flagsAA4 & 0x40000000)) {
    stop:
        fn_800FE8C0(obj, 3, 0);
        return;
    }
    if (AT(u8, obj, 0x7E7)) {
        if (AT(u32, p, 0x38) & 0x40) {
            fn_800FE8C0(obj, 2, 6);
        } else if (AT(u32, p, 0x38) & 0x10) {
            fn_800FE8C0(obj, 2, 5);
        } else {
            fn_800FE8C0(obj, 2, 4);
        }
    }
}
