#include "game.h"

void fn_8019CAC0(s32);
extern f32 lbl_80200CD8[];
extern u8 lbl_8022115C[];

void fn_800CBEF0(void *arg0) {
    s32 temp_r9;
    s32 var_r30;

    var_r30 = 0;
    temp_r9 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 1;
    if (temp_r9 != 0) {
        fn_8019CAC0(arg0);
        return;
    }
    if (((*(f32 *)((u8 *)arg0 + 0xB4)) < lbl_80200CD8[0]) || (((*(f32 *)((u8 *)arg0 + 0xA8)) < lbl_80200CD8[0]) && ((*(f32 *)((u8 *)arg0 + 0xAC)) < lbl_80200CD8[0]) && ((*(f32 *)((u8 *)arg0 + 0xB0)) < lbl_80200CD8[0]))) {
        var_r30 = 1;
    }
    ((void (**)(void *))lbl_8022115C)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
    if (var_r30 != 0) {
        fn_8019CAC0((s32) arg0);
    }
}
