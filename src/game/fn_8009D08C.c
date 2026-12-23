#include "game.h"

void fn_800E36CC(s32);
void fn_800FE808(s32, f32, f32);
extern f32 lbl_801FE9E0[];
extern f32 lbl_801FE9F0[];

void fn_8009D08C(void *arg0) {
    f32 temp_f31;
    s32 temp_r9;
    s32 var_r0;
    s16 temp_r0;

    temp_f31 = lbl_803381B0->value52484;
    temp_r9 = lbl_803381B0->flagsAA4 & 0x40000000;
    if ((temp_r9 != 0) && ((s32) lbl_803381B0->value52453 != 0)) {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFFFFB;
    } else {
        var_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) | 4;
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = var_r0;
    fn_800E36CC(arg0);
    fn_800FE808(arg0, temp_f31 * lbl_801FE9E0[0], (*(f32 *)((u8 *)arg0 + 0x70)));
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x277));
    if (temp_r0 <= 0x14U) {
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x277)) = (u8) (s32) ((f32) (f64) temp_r0 - (temp_f31 * lbl_801FE9F0[0]));
}
