#include "game.h"
void fn_800D74AC(void) {
    register u8 *game __asm__("r9") = (u8 *)lbl_803381B0;
    register u8 *base __asm__("r7");
    register s32 outer __asm__("r10") = 0;
    register s32 inner __asm__("r11");
    register s32 nextOuter __asm__("r8");
    register s32 offset __asm__("r9");
    register s32 value __asm__("r6") = 5;
    register s32 nextInner __asm__("r0");
    __asm__ volatile("" : "+r"(game));
    base = game + 0x730;
    do {
        inner = 0;
        do {
            offset = inner * 10;
            nextInner = inner + 1;
            inner = (s16)nextInner;
            base[outer + offset] = (u8)value;
        } while (inner <= 3);
        nextOuter = outer + 1;
        outer = (s16)nextOuter;
    } while (outer <= 9);
}
