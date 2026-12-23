#include "game.h"

void fn_800C42C4(s32);
void fn_8019CAC0(s32);
extern f32 lbl_80200C60[];
extern u8 lbl_8022114C[];

void fn_800CB854(void *arg0) {
    s32 var_r30;

    var_r30 = 0;
    ((void (**)(void *))lbl_8022114C)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
    fn_800C42C4(arg0);
    if (((*(f32 *)((u8 *)arg0 + 0xB4)) < lbl_80200C60[0]) || (((*(f32 *)((u8 *)arg0 + 0xA8)) < lbl_80200C60[0]) && ((*(f32 *)((u8 *)arg0 + 0xAC)) < lbl_80200C60[0]) && ((*(f32 *)((u8 *)arg0 + 0xB0)) < lbl_80200C60[0]))) {
        var_r30 = 1;
    }
    if (var_r30 != 0) {
        fn_8019CAC0(arg0);
    }
    if ((*(s32 *)((u8 *)arg0 + 0xD0)) & 1) {
        fn_8019CAC0(arg0);
    }
}
