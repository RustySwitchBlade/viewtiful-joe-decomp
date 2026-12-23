#include "game.h"

extern u8 lbl_80217138[];

void fn_8004EB24(void *arg0) {
    s16 temp_r0;
    s16 var_r0;

    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 800.0f;
    if (((*(f32 *)((u8 *)arg0 + 0x9DC)) > 0.0f) && ((*(f32 *)((u8 *)arg0 + 0x7DC)) <= 0.0f)) {
        (*(u16 *)((u8 *)arg0 + 0x1050)) = 0x32;
        (*(u8 *)((u8 *)arg0 + 0x1041)) = 1;
    }
    ((void (**)(void *))lbl_80217138)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    temp_r0 = (*(s16 *)((u8 *)arg0 + 0xFAC));
    if (temp_r0 <= 0x3E7) {
        var_r0 = 2;
    } else {
        if (temp_r0 > 0xA69) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
            __asm__ volatile("" ::: "memory");
        }
    }
    (*(u16 *)((u8 *)arg0 + 0x9BA)) = var_r0;
}
