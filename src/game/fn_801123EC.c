#include "game.h"

void fn_80112430();
void fn_801125C8();

void fn_801123EC(void) {
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsA70 & 0x8000;
    if (temp_r9 != 0) {
        fn_80112430();
    }
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0xA74)) & 0x01000000) {
        fn_801125C8();
    }
}
