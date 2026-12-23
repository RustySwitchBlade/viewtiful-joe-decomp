#include "game.h"

void fn_800987A0(s32);
extern f32 lbl_801FE630[];

void fn_80098984(void *arg0) {
    f32 temp_f31;
    s16 temp_r0;

    temp_f31 = lbl_803381B0->value52484;
    fn_800987A0(arg0);
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x277));
    if (temp_r0 <= 0x14U) {
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x277)) = (u8) (s32) ((f32) (f64) temp_r0 - (temp_f31 * lbl_801FE630[0]));
}
