#include "game.h"

void PADControlMotor(s32, s32);

void fn_800F9330(void) {
    s32 temp_r0;
    s32 temp_r9;

    if ((lbl_803381B4 & 0x04000000) && ((s32) lbl_803381B0->flagsA80 >= 0)) {
        temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x5242C));
        if (temp_r9 != 0) {
            temp_r0 = temp_r9 - 1;
            (*(s32 *)((u8 *)lbl_803381B0 + 0x5242C)) = temp_r0;
            if (temp_r0 != 0) {
                PADControlMotor(0, 1);
                return;
            }
        }
        PADControlMotor(0, 0);
    }
}
