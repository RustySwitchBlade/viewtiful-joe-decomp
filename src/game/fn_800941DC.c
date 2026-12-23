#include "game.h"

void fn_800943C4(s32);
extern f32 lbl_801FE2B4[];
extern f32 lbl_801FE2B8[];

void fn_800941DC(void *arg0) {
    f32 temp_f13;
    f32 temp_f31;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    temp_f31 = lbl_803381B0->value52484;
    if ((s32) temp_r0 != 0) {
        if ((s32) temp_r0 == 1) {
            fn_800943C4(arg0);
        }
    }
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7EC));
    if (temp_f13 != lbl_801FE2B4[0]) {
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) ((temp_f31 * lbl_801FE2B8[0]) + temp_f13);
    }
}
