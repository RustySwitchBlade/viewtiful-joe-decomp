#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
void fn_800FE808(s32, f32, f32);
void fn_800FE8C0(s32, s32, s32);

void fn_8005E190(void *arg0) {
    f32 temp_f0;
    f32 temp_f31;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0, 0, 0x11, 6);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        fn_800E36CC(arg0);
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7BC)) * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
        fn_800FE808(arg0, (*(f32 *)((u8 *)arg0 + 0x7C0)) * temp_f31, (*(f32 *)((u8 *)arg0 + 0x70)));
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7C0)) - temp_f31;
        (*(f32 *)((u8 *)arg0 + 0x7C0)) = temp_f0;
        if (temp_f0 < 5.0f) {
            (*(f32 *)((u8 *)arg0 + 0x6C)) = (f32) 0.0f;
            fn_800FE8C0(arg0, 1, 3);
        }
        return;
    }
}
