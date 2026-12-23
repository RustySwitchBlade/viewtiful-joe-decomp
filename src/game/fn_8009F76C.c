#include "game.h"

s32 fn_8009F76C(s32 id) {
    u8 *game = (u8 *)lbl_803381B0;
    u8 *entry = (u8 *)*(u32 *)(game + 4);
    u32 count = *(u32 *)(game + 0x38);
    register u8 *end asm("r0");
    register u8 *loop_end asm("r11");
    s16 matches = 0;

    end = entry + count * 0x1270;
    if (entry >= end) return 0;
    loop_end = end;
    do {
        if ((*(u32 *)(entry + 0x8c) & 1) != 0 && *(u8 *)(entry + 0x94) == id) {
            matches = (s16)(matches + 1);
        }
        entry += 0x1270;
    } while (entry < loop_end);
    return matches;
}
