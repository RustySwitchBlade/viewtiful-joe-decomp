#include "game.h"

void fn_800CEB24(void *arg0) {
    u8 *entity = (u8 *)arg0;
    register u8 *game __asm__("r9") = (u8 *)lbl_803381B0;
    register u8 *game2 __asm__("r10");
    register u32 reg9 __asm__("r9");
    register u32 reg11 __asm__("r11");
    register u32 bits __asm__("r0");
    reg9 = *(u32 *)(game + 0xAA4) & 0x40000000;
    if (reg9)
        *(u32 *)(entity + 0xD0) &= ~(1 << 12);
    else
        *(u32 *)(entity + 0xD0) |= 1;
    game2 = (u8 *)lbl_803381B0;
    reg9 = 0x08000010;
    reg11 = 0x08000000;
    bits = *(u32 *)(game2 + 0xA70);
    if ((bits & reg9) == reg11)
        *(u32 *)(entity + 0xD0) &= ~(1 << 12);
    *(f32 *)(entity + 0xB4) *= *(f32 *)(entity + 0xC4);
}
