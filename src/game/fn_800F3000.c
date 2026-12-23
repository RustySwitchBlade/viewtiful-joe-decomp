#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800F3000(void *arg0) {
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsAAC & 0x20000000;
    if (temp_r9 != 0) {
        fn_800FE8C0(arg0, 1, 1);
    }
}
