#include "game.h"

void fn_800D5FC4();

void fn_800D74F0(void) {
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsA80 & 0x10;
    if (temp_r9 == 0) {
        fn_800D5FC4();
    }
}
