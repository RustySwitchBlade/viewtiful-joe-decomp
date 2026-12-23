#include "game.h"

void fn_801380D4(s32);
void fn_80138264(s32);

void fn_80138090(s32 arg0) {
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsA70 & 0x08000000;
    if (temp_r9 == 0) {
        fn_801380D4(arg0);
        fn_80138264(arg0);
    }
}
