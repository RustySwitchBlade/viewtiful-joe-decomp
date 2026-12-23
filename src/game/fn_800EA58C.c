#include "game.h"

extern f32 lbl_802022C8[];

void fn_800EA58C(void *arg0, s32 arg1, f32 *arg2, s32 arg3, f32 farg0) {
    f32 temp_f0;
    u8 var_r9;

    temp_f0 = *arg2 + lbl_803381B0->value52484;
    *arg2 = temp_f0;
    if (temp_f0 > farg0) {
        *arg2 = lbl_802022C8[0];
        (*(u8 *)((u8 *)arg0 + 0x2BF)) = 1;
        (*(u8 *)((u8 *)arg0 + 0x2AC)) = 0;
        if (arg1 == 0) {
            (*(u8 *)((u8 *)arg0 + 0x2B4)) += 1;
        } else {
            (*(u8 *)((u8 *)arg0 + 0x2B4)) -= 1;
        }
        if ((s8) (*(u8 *)((u8 *)arg0 + 0x2B4)) >= arg3) {
            (*(u8 *)((u8 *)arg0 + 0x2B4)) = 0U;
        }
        if ((*(u8 *)((u8 *)arg0 + 0x2B4)) & 0x80) {
            (*(u8 *)((u8 *)arg0 + 0x2B4)) = (u8) (arg3 - 1);
        }
    }
}
