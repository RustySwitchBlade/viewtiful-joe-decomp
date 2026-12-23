#include "game.h"

u8 fn_8019D630(void) {
    s32 temp_r9_2;
    register s32 var_r3 asm("r3");
    u16 temp_r11;
    u32 temp_r9;

    temp_r11 = (*(u16 *)((u8 *)lbl_803381B0 + 0xC2));
    temp_r9 = temp_r11 >> 1U;
    temp_r9_2 = (((temp_r9 + (temp_r11 >> 8U)) << 8) & 0xFF00) | (u8) temp_r9;
    var_r3 = temp_r9_2;
    if (var_r3 == (s32) temp_r11) {
        var_r3 = temp_r9_2 + 0x101;
    }
    (*(u16 *)((u8 *)lbl_803381B0 + 0xC2)) = (u16) var_r3;
    return (u8) ((u32) var_r3 >> 8U);
}
