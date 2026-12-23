#include "game.h"

void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_80208B18[];
extern f32 lbl_80208B1C[];
extern f32 lbl_80208B20[];
extern f32 lbl_80208B24[];
extern f32 lbl_80208B28[];

void fn_8014E8D0(void *arg0) {
    f32 var_f0;
    void *temp_r3;

    var_f0 = lbl_80208B18[0];
    if (lbl_803381B0->flagsA70 & 0x8000) {
        var_f0 = lbl_80208B1C[0];
    }
    temp_r3 = fn_800F47C8(-1, 0x40007, 0x23, 0, 0xFF, 0x202, 0, lbl_80208B24[0], lbl_80208B18[0], var_f0 + lbl_80208B20[0], lbl_80208B28[0]);
    if ((temp_r3 != NULL) && (lbl_803381B0->flagsA70 & 0x8000)) {
        (*(u8 *)((u8 *)temp_r3 + 0x91)) = 2;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
