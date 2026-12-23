#include "game.h"

void fn_8018A190(void) {
    register u8 *game __asm__("r10");
    register s32 count __asm__("r9");
    register s32 loop_count __asm__("r11");
    register u8 *loop_base __asm__("r9");
    register u8 *object __asm__("r8");
    register u8 *initial_end __asm__("r0");
    u8 *end;
    register u32 top __asm__("r5");
    register u32 state __asm__("r6");
    register u8 *saved __asm__("r7");
    register s32 index __asm__("r9");
    register u32 *words __asm__("r10");
    register u32 raw __asm__("r0");
    register u32 word __asm__("r11");
    register u32 mask __asm__("r0");
    register u32 test __asm__("r9");
    game = (u8 *)lbl_803381B0;
    count = *(s32 *)(game + 0x54);
    object = *(u8 **)(game + 0x20);
    initial_end = object + (((count << 6) + count) << 3);
    if (object >= initial_end) return;
    top = 0x80000000;
    state = 3;
    saved = game;
    do {
        raw = *(u8 *)(object + 0xCF);
        index = (s8)raw;
        if (index != -1) {
            words = (u32 *)(game + 0xAB0);
            word = *(u32 *)((u8 *)words + ((index >> 5) << 2));
            mask = top >> (raw & 31);
            test = word & mask;
            if (test) *(u32 *)(object + 0x8C) = state;
        }
        game = saved;
        object += 0x208;
        loop_count = *(s32 *)(game + 0x54);
        loop_base = *(u8 **)(game + 0x20);
        end = loop_base + (((loop_count << 6) + loop_count) << 3);
    } while (object < end);
}
