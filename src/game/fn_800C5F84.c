#include "game.h"

void fn_800C42C4(s32);
void fn_8019CAC0(s32);
extern u8 lbl_8022102C[];

void fn_800C5F84(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    s32 temp_r9;
    s32 var_r30;

    var_r30 = 0;
    temp_r9 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 1;
    if (temp_r9 != 0) {
        fn_8019CAC0(arg0);
        return;
    }
    ((void (**)(void *))lbl_8022102C)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
    fn_800C42C4(arg0);
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x228));
    if (temp_f13 != 0.0f) {
        temp_f0 = temp_f13 - 1.0f;
        (*(f32 *)((u8 *)arg0 + 0x228)) = temp_f0;
        if (temp_f0 == 0.0f) {
            var_r30 = 1;
        }
    }
    if (((*(f32 *)((u8 *)arg0 + 0xB4)) < 1.0f) || (((*(f32 *)((u8 *)arg0 + 0xA8)) < 1.0f) && ((*(f32 *)((u8 *)arg0 + 0xAC)) < 1.0f) && ((*(f32 *)((u8 *)arg0 + 0xB0)) < 1.0f))) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        fn_8019CAC0((s32) arg0);
    }
}
