#include "game.h"

extern u8 lbl_802DE2F4[];

void fn_8012371C(void) {
    s32 var_ctr;
    s8 *temp_r10;
    s8 *var_r11;
    s32 var_r8;

    var_r8 = 0;
    do {
        var_ctr = 0x327C;
        temp_r10 = (var_r8 * 0x327C) + lbl_802DE2F4;
        var_r11 = temp_r10;
loop_2:
        *var_r11 = 0;
        var_r11 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_2;
        }
        (*(u16 *)((u8 *)temp_r10 + 0x2)) = var_r8;
        var_r8 += 1;
    } while (var_r8 <= 3U);
}
