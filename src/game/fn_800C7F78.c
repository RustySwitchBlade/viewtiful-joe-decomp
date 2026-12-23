#include "game.h"

void fn_8019CAC0();

void fn_800C7F78(void) {
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsA70 & 0x200000;
    if (temp_r9 == 0) {
        fn_8019CAC0();
    }
}
