#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_8005DBF8(void *arg0) {
    f32 temp_f0;
    f32 temp_f31;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0, 0, 0x11, 6);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        (*(f32 *)((u8 *)arg0 + 0x7C8)) = (f32) ((f32) (f64) ((*(u8 *)((u8 *)arg0 + 0x95)) - 2) * 12.0f);

    case 1:
        fn_800E36CC(arg0);
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7C8)) - temp_f31;
        (*(f32 *)((u8 *)arg0 + 0x7C8)) = temp_f0;
        if ((temp_f0 <= 0.0f)) {
            fn_800FE8C0(arg0, 1, 1);
        }
        return;
    }
}
