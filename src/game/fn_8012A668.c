#include "game.h"

void fn_8012A668(void) {
    s32 temp_r11;

    temp_r11 = (*(s32 *)((u8 *)lbl_803381B0 + 0x52504));
    if (temp_r11 > 0) {
        (*(s32 *)((u8 *)lbl_803381B0 + 0x52504)) = (s32) (temp_r11 - 1);
    }
}
