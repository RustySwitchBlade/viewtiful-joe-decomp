#include "game.h"

void fn_8019CAC0(s32);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

void fn_800D1044(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    register f32 temp_f13 asm("fr13");
    f32 temp_f13_2;
    f32 temp_f13_3;
    f32 temp_f13_4;
    f32 temp_f1;
    f32 temp_f1_2;
    register f32 var_f0 asm("fr0");
    f32 var_f0_2;
    s16 temp_r0_2;
    s32 temp_r9;
    register u8 temp_r0 asm("r0");
    u8 temp_r9_2;
    register void *temp_r6 asm("r6");

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0xA6));
    temp_r6 = arg0 + 0x114;
    switch ((s32) temp_r0) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x10C)) = 0x01040100;
        temp_r0_2 = (*(s16 *)((u8 *)temp_r6 + 0x34));
        (*(f32 *)((u8 *)temp_r6 + 0xC)) = (f32) (f64) (0xFF / temp_r0_2);
        (*(f32 *)((u8 *)temp_r6 + 0x10)) = (f32) (((*(f32 *)((u8 *)temp_r6 + 0x14)) - (*(f32 *)((u8 *)arg0 + 0x98))) / (f32) (f64) temp_r0_2);
        (*(u8 *)((u8 *)arg0 + 0xA6)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA6)) + 1);
        return;
    case 1:
        (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) + (*(f32 *)((u8 *)temp_r6 + 0xC)));
        (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + (*(f32 *)((u8 *)temp_r6 + 0x10)));
        __asm__ volatile("" ::: "memory");
        temp_r9 = (u16) (*(s16 *)((u8 *)temp_r6 + 0x34)) - 1;
        (*(s16 *)((u8 *)temp_r6 + 0x34)) = temp_r9;
        if (temp_r9 & 0x8000) {
            (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) (*(f32 *)((u8 *)temp_r6 + 0x14));
            (*(s32 *)((u8 *)arg0 + 0x10C)) = 0;
            (*(u8 *)((u8 *)arg0 + 0xA6)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA6)) + 1);
            return;
        }
        return;
    case 2:
        if ((s16) (*(s16 *)((u8 *)temp_r6 + 0x38)) >= 0) {
            (*(u16 *)((u8 *)temp_r6 + 0x36)) = (u16) ((*(u16 *)((u8 *)temp_r6 + 0x36)) - 1);
        }
        if ((s16) (*(u16 *)((u8 *)temp_r6 + 0x36)) < 0) {
            temp_r9_2 = (*(u8 *)((u8 *)arg0 + 0xA6)) + 1;
            (*(u8 *)((u8 *)arg0 + 0xA6)) = temp_r9_2;
            temp_f1 = fn_8019D704() * 40.0f;
            (*(f32 *)((u8 *)arg0 + 0x88)) = temp_f1;
            (*(f32 *)((u8 *)arg0 + 0x58)) = (f32) (temp_f1 / 80.0f);
            temp_f1_2 = -fn_8019D6A4() + 1.0f;
            (*(f32 *)((u8 *)arg0 + 0x5C)) = temp_f1_2;
            (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) (fn_8019D6A4() + 0.3f);
            return;
        }
        break;
    case 3:
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x230));
        if (temp_f13 > 4.0f) {
            var_f0 = temp_f13 - 4.0f;
            goto block_18;
        }
        if (temp_f13 < -4.0f) {
            var_f0 = temp_f13 + 4.0f;
block_18:
            (*(f32 *)((u8 *)arg0 + 0x230)) = var_f0;
        }
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x234));
        if (temp_f13_2 > 4.0f) {
            var_f0_2 = temp_f13_2 - 4.0f;
            goto block_23;
        }
        if (temp_f13_2 < -4.0f) {
            var_f0_2 = temp_f13_2 + 4.0f;
block_23:
            (*(f32 *)((u8 *)arg0 + 0x234)) = var_f0_2;
        }
        temp_f13_3 = (*(f32 *)((u8 *)arg0 + 0x40));
        if ((temp_f13_3 > 600.0f) || (temp_f13_3 < -100.0f) || (temp_f13_4 = (*(f32 *)((u8 *)arg0 + 0x44)), ((temp_f13_4 > 550.0f) != 0)) || (temp_f13_4 < -100.0f)) {
            fn_8019CAC0(arg0);
        }
        break;
    }
}
