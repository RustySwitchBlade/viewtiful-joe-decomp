#include "game.h"

void *fn_8009F844(s32 id_arg) {
    register u8 *game asm("r11") = (u8 *)lbl_803381B0;
    register s32 i asm("r10") = 0;
    register s32 id asm("r7") = id_arg;
    register u8 *saved_game asm("r8") = game;

    while ((u32)i < *(u32 *)(game + 0x38)) {
        register s32 next asm("r0");
        register u32 offset asm("r0") = i * 0x1270;
        register u8 *base asm("r9") = (u8 *)*(u32 *)(game + 4);
        u8 *entry = base + offset;
        register u32 flags asm("r11") = *(u32 *)(entry + 0x8c);
        if ((flags & 1) != 0 && *(u8 *)(entry + 0x94) == id) {
            return entry;
        }
        game = saved_game;
        next = i + 1;
        i = (s16)next;
    }
    return 0;
}
