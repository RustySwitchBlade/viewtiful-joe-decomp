#include "game.h"

void fn_800C5758(s32);
f64 fn_801B5398(f32);
extern f64 lbl_80201170[];

void fn_800D1690(void *arg0) {
    f32 temp_f0;
    f32 temp_f31;
    f32 temp_f31_2;
    void *temp_r31;

    temp_r31 = arg0 + 0x114;
    temp_f31 = lbl_803381B0->value52484;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0xA4)) == 0) {
        (*(f32 *)((u8 *)temp_r31 + 0x14)) = (f32) 0.0f;
        (*(f32 *)((u8 *)temp_r31 + 0x18)) = (f32) (*(f32 *)((u8 *)arg0 + 0x44));
    }
    fn_800C5758(arg0);
    temp_f0 = (temp_f31 * 10.0f) + (*(f32 *)((u8 *)temp_r31 + 0x14));
    (*(f32 *)((u8 *)temp_r31 + 0x14)) = temp_f0;
    if ((temp_f0 >= 360.0f)) {
        (*(f32 *)((u8 *)temp_r31 + 0x14)) = (f32) (temp_f0 - 360.0f);
    }
    temp_f31_2 = (*(f32 *)((u8 *)temp_r31 + 0x18));
    (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((fn_801B5398(((*(f32 *)((u8 *)temp_r31 + 0x14)) * 3.1415927f) / 180.0f) * lbl_80201170[0]) + (f64) temp_f31_2);
}
