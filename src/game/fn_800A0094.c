#include "game.h"

void fn_800A0094(s32 value0, s32 value1) {
    u8 *game = (u8 *)lbl_803381B0;
    u8 *work = game + 0x50000;
    s16 count;
    u16 next;
    register u8 *array0 asm("r9");
    register u8 *array1 asm("r11");

    *(volatile u32 *)(game + 0xa70) |= 8;
    count = *(volatile s16 *)(work + 0x260c);
    if (count > 15) {
        return;
    }
    array0 = work + 0x258c;
    array1 = work + 0x25cc;
    *(volatile s32 *)(array0 + count * 4) = value0;
    count = *(volatile s16 *)(work + 0x260c);
    *(volatile s32 *)(array1 + count * 4) = value1;
    next = *(volatile u16 *)(work + 0x260c);
    *(volatile u16 *)(work + 0x260c) = next + 1;
}
