#include "game.h"

f32 fn_80032EF8(f32);
void fn_800DD9A0(s32, s32);
s32 fn_80129E1C(s32, s32, s32);
f32 fn_8019D6A4();
extern u8 lbl_8021DBF0[];

void fn_800A6920(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r0_2;
    s32 temp_r9;
    u8 temp_r0;
    void *temp_r11;
    void *temp_r11_2;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_803381B0->value52484);
    switch ((s32) temp_r0) {
    case 0:
        temp_r11 = (*(s32 *)((u8 *)arg0 + 0xFE0));
        if (temp_r11 != NULL) {
            (*(f32 *)((u8 *)temp_r11 + 0xC4)) = (f32) 0.2f;
            (*(s32 *)((u8 *)arg0 + 0xFE0)) = (void *) temp_r0;
        }
        temp_r0_2 = (*(u16 *)((u8 *)arg0 + 0x9B4));
        temp_r9 = temp_r0_2 & ~4;
        (*(s16 *)((u8 *)arg0 + 0x9B4)) = temp_r9;
        if (temp_r0_2 & 1) {
            temp_r11_2 = (*(s32 *)((u8 *)arg0 + 0x1070));
            (*(s16 *)((u8 *)arg0 + 0x9B4)) = (s16) (temp_r9 & ~1);
            (*(u16 *)((u8 *)temp_r11_2 + 0x9BC)) = (u16) ((*(u16 *)((u8 *)temp_r11_2 + 0x9BC)) - 1);
        }
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFCF);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (((*(f32 *)((u8 *)arg0 + 0x64)) <= (*(f32 *)((u8 *)arg0 + 0x2D4)))) {
            fn_80129E1C(arg0, 2, 0);
            temp_f1 = fn_8019D6A4();
            temp_f0 = temp_f1 * 60.0f;
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
            (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) -((temp_f1 * 60.0f) + temp_f0);
            return;
        }
        fn_800DD9A0(arg0, lbl_8021DBF0);
        return;
    case 2:
        temp_f1_2 = fn_80032EF8((*(f32 *)((u8 *)arg0 + 0x68)));
        if ((temp_f1_2 >= 550.0f) && (temp_f1_2 < 850.0f)) {
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
        }
        return;
    }
}
