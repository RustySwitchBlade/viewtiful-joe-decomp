#include "game.h"

void fn_8019BEFC(void) {
    register u8 *game asm("r10") = (u8 *)lbl_803381B0;
    register s32 i asm("r8") = 0;
    register u8 *poolBase asm("r9") = game + 0x50000;
    register u32 *bitset asm("r6") = (u32 *)(poolBase - 0x3D20);
    register u8 *savedGame asm("r7");
    u32 count = *(u32 *)(game + 0x44);

    if ((u32)i >= count) return;
    savedGame = game;
    do {
        u32 bits = bitset[i >> 5];
        if ((bits >> (i & 31)) & 1) {
            u8 *entity = *(u8 **)(game + 0x10) + i * 0x388;
            u16 id = *(u16 *)(entity + 0x222);
            if (id == 0x120 || id == 0x126)
                *(u32 *)(entity + 0xD0) |= 0x1000;
        }
        game = savedGame;
        {
            register s32 next asm("r0");
            register u32 reload asm("r9");
            next = i + 1;
            __asm__ volatile ("" : "+r" (next));
            reload = *(volatile u32 *)(game + 0x44);
            i = (s16)next;
            count = reload;
        }
    } while ((u32)i < count);
}
