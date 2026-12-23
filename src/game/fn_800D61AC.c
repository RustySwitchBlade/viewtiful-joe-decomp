#include "game.h"
s32 fn_800D61AC(void) {
    register u8 *game __asm__("r9") = (u8 *)lbl_803381B0;
    register s32 count __asm__("r3") = 0;
    register s32 i __asm__("r11") = 0;
    register s32 limit __asm__("r10") = *(s16 *)(game + 0x66);
    register u8 *table __asm__("r8");
    register u8 *entry __asm__("r9");
    register u32 temp __asm__("r0");
    __asm__ volatile("" : "+r"(count));
    if (count >= limit)
        return count;
    table = *(u8 **)(game + 0x30);
    do {
        entry = table + i * 288;
        temp = *(u32 *)(entry + 0x8C) & 3;
        if (temp == 3) {
            temp = count + 1;
            count = (s8)temp;
        }
        temp = i + 1;
        i = (s16)temp;
    } while (i < limit);
    return count;
}
