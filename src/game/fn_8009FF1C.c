#include "game.h"


void fn_8009FF1C(void) {
    register u8 *game asm("r10") = (u8 *)lbl_803381B0;
    register s32 i asm("r8") = 0;
    register u32 entityOffset asm("r7");
    register u32 zero asm("r11") = 0;
    register u8 *bitset asm("r6") = game + 0x4C2E0;

    *(u16 *)(game + 0x5260C) = zero;
    *(u32 *)(game + 0xA70) &= ~0x8;
    if ((u32)i >= *(volatile u32 *)(game + 0x44))
        return;
    entityOffset = 0;
    do {
        u32 bits = *(u32 *)(bitset + (i >> 5) * 4);
        if ((bits >> (i & 31)) & 1)
            *(u32 *)((u8 *)*(void **)(game + 0x10) + entityOffset + 0xD0) &= ~0x08000000;
        i++;
        entityOffset += 0x388;
    } while ((u32)i < *(volatile u32 *)(game + 0x44));
}
