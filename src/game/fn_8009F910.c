#include "game.h"

void *fn_8009F910(void *arg0) {
    register u8 *game asm("r11") = (u8 *)lbl_803381B0;
    register s32 i asm("r10") = 0;
    register u8 *arg asm("r8") = (u8 *)arg0;
    register u8 *saved_game asm("r7") = game;

    while ((u32)i < *(u32 *)(game + 0x38)) {
        register s32 next_index asm("r0");
        register u32 offset asm("r0") = i * 0x1270;
        register u8 *base asm("r9") = (u8 *)*(u32 *)(game + 4);
        u8 *entry = base + offset;
        register u32 flags asm("r11") = *(u32 *)(entry + 0x8c);
        if ((flags & 1) != 0 && arg != entry &&
            ((*(u32 *)(entry + 0x94) & 0xffff0000) ==
             (*(u32 *)(arg + 0x94) & 0xffff0000))) {
            return entry;
        }
        next_index = i + 1;
        game = saved_game;
        i = (s16)next_index;
    }
    return 0;
}
