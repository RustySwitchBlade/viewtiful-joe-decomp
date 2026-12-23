#include "game.h"
GameEntity *fn_800D6204(s32 id) {
    register u8 *game __asm__("r9") = (u8 *)lbl_803381B0;
    register s32 i __asm__("r11") = 0;
    register s32 limit __asm__("r10");
    register u8 *table __asm__("r8");
    register u8 *entry __asm__("r3");
    register u32 temp __asm__("r9");
    register s32 next __asm__("r0");
    register s32 offset __asm__("r0");
    __asm__ volatile("" : : "r"(id));
    limit = *(s16 *)(game + 0x66);
    if (i < limit) {
        table = *(u8 **)(game + 0x30);
        do {
            offset = i * 288;
            entry = table + offset;
            temp = *(u32 *)(entry + 0x8C) & 3;
            if (temp == 3 && entry[0x94] == id)
                return (GameEntity *)entry;
            next = i + 1;
            i = (s16)next;
        } while (i < limit);
    }
    __asm__ volatile("" : "+r"(i));
    return 0;
}
