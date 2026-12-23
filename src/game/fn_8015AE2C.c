#include "game.h"

s32 fn_8009F844(s32);
void fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_80209B74[];
extern f32 lbl_80209B78[];
extern f32 lbl_80209B7C[];
extern f32 lbl_80209B80[];

void fn_8015AE2C(void *arg0) {
    s32 temp_r9;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x90)) == 0) {
        temp_r9 = lbl_803381B0->flagsA70 & 0x08000000;
        if ((temp_r9 == 0) && (fn_8009F844(0xC7) == 0)) {
            fn_800F47C8(-1, 0x40007, 0xDA, 0, 0xFF, 2, 0, lbl_80209B74[0], lbl_80209B78[0], lbl_80209B7C[0], lbl_80209B80[0]);
        }
    }
}
