#include "game.h"

void fn_800D8D60(s32);
void fn_800D9044(s32);
s32 fn_800D9A08();

void fn_800D8CF0(void) {
    s32 temp_r11;

    if (fn_800D9A08() == 0) {
        temp_r11 = (*(s32 *)((u8 *)lbl_803381B0 + 0xDC));
        if ((temp_r11 != -1) && ((s32) lbl_803381B0->modeC8C != 8)) {
            (*(s32 *)((u8 *)lbl_803381B0 + 0xDC)) = (s32) (temp_r11 + 1);
        }
        if (!(lbl_803381B0->flagsA70 & 0x200000)) {
            fn_800D8D60(0);
            return;
        }
        fn_800D9044(0);
    }
}
