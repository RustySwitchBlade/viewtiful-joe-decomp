#include "game.h"

extern u8 lbl_80226150[];

void fn_800F6ECC(void *arg0) {
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    f32 temp_f13_2;

    temp_f11 = lbl_803381B0->value52484;
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7B0)) - (temp_f11 * 1.8f);
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = temp_f13;
        if (temp_f13 < -22.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7B0)) = (f32) -22.0f;
        }
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7B0));
        temp_f12 = temp_f13_2 * temp_f11;
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x64)) + temp_f12) - temp_f12);
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = (f32) (temp_f13_2 + 1.0f);
    }
    ((void (**)(void *))lbl_80226150)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
