#include "game.h"

void fn_800D3268(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_r5;
    void *temp_r11;

    var_r5 = arg2;
    if (var_r5 >= 0) {
        if (var_r5 > 0x415) {
            var_r5 = 0x415;
        }
        temp_r11 = (u8 *)lbl_803381B0 + ((var_r5 * 0x10) + 0x4E1EC);
        (*(s32 *)((u8 *)arg0 + 0x4)) = arg1;
        (*(s32 *)((u8 *)arg0 + 0x0)) = arg0;
        (*(s32 *)((u8 *)arg0 + 0x8)) = (void *) (*(s32 *)((u8 *)temp_r11 + 0x8));
        (*(s32 *)((u8 *)arg0 + 0xC)) = arg3;
        (*(s32 *)((u8 *)temp_r11 + 0x8)) = arg0;
    }
}
