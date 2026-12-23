#include "game.h"

void fn_800DD9A0(s32, s32);
extern u8 lbl_8021DECC[];
extern u8 lbl_8021E008[];
extern u8 lbl_8021E040[];
extern u8 lbl_8021E078[];

void fn_800A8624(void *arg0) {
    f32 temp_f12;
    f32 temp_f13;

    temp_f12 = lbl_803381B0->value52484;
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0xA4)) + temp_f12;
    (*(f32 *)((u8 *)arg0 + 0xA8)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xA8)) + temp_f12);
    (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f13;
    ((void (**)(void *))lbl_8021DECC)[(*(u8 *)((u8 *)arg0 + 0x92))](arg0);
    if (!((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021E008);
        fn_800DD9A0(arg0, lbl_8021E040);
        fn_800DD9A0(arg0, lbl_8021E078);
    }
}
