#include "game.h"
s32 fn_800D6264(s32 threshold) {
    register u8 *game __asm__("r9") = (u8 *)lbl_803381B0;
    register s32 i __asm__("r10") = 0;
    register s32 limit __asm__("r8") = *(s16 *)(game + 0x66);
    register u8 *base __asm__("r7");
    register u8 *entry __asm__("r11");
    register u32 temp __asm__("r0");
    register u32 flags __asm__("r9");
    register s32 next __asm__("r0");
    register s32 zero __asm__("r6");
    __asm__ volatile("" : "+r"(i));
    if (i < limit) {
        base = game;
        zero = 0;
        do {
            entry = *(u8 **)(base + 0x30) + i * 288;
            flags = *(u32 *)(entry + 0x8C) & 3;
            if (flags == 3) {
                u16 current = *(u16 *)(entry + 0xB6);
                if ((s16)current > threshold) {
                    temp = current - 1;
                    *(u16 *)(entry + 0xB6) = (u16)temp;
                    if (temp & 0x8000)
                        *(u16 *)(entry + 0xB6) = (u16)zero;
                }
            }
            next = i + 1;
            i = (s16)next;
        } while (i < limit);
    }
    return 0;
}
