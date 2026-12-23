#include "game.h"

void fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
extern f32 lbl_802046EC[];
extern f32 lbl_802046F0[];
extern f32 lbl_802046F4[];

void fn_801169FC(void) {
    fn_800F47C8(-1, 7, 0x6C, 0, 0xFF, lbl_802046EC[0], lbl_802046F0[0], lbl_802046F4[0], lbl_802046EC[0], 0x202, 0);
    lbl_803381B0->flagsA70 |= 0x1000;
}
