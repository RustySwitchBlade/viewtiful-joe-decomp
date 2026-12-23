#include "game.h"

void fn_80067FD8(s32, s32);
void fn_80068020(s32, s32);
extern f32 lbl_80338110;

void fn_80067154(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f0;
    f32 var_f13;
    s32 temp_r11_2;

    switch (*(u8 *)((u8 *)arg0 + 0x92)) {
    case 0:
        temp_r11_2 = (*(s32 *)((u8 *)arg0 + 0xA14));
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) (temp_r11_2 | 0x04000000);
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x97) {
            (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) (temp_r11_2 | 0x05000000);
        }
        (*(u16 *)((u8 *)arg0 + 0x9B4)) = 0;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0xA00)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        return;
    case 2:
        if ((s16) (*(u16 *)((u8 *)arg0 + 0x9B4)) > 2) {
            var_f0 = (*(f32 *)((u8 *)arg0 + 0x6C)) + fn_800E9408((*(f32 *)((u8 *)arg0 + 0x6C)), 0.0f, lbl_80338110 * 0.008726646f);
            (*(f32 *)((u8 *)arg0 + 0x6C)) = var_f0;
            if ((var_f0 >= 3.1415927f)) {
                do {
                    var_f0 -= 6.2831855f;
                } while ((var_f0 >= 3.1415927f));
                (*(f32 *)((u8 *)arg0 + 0x6C)) = var_f0;
            }
            var_f13 = (*(f32 *)((u8 *)arg0 + 0x6C));
            if ((var_f13 <= -3.1415927f)) {
                do {
                    temp_f0 = var_f13 + 6.2831855f;
                    var_f13 = temp_f0;
                } while ((temp_f0 <= -3.1415927f));
                (*(f32 *)((u8 *)arg0 + 0x6C)) = temp_f0;
            }
        }
        fn_80068020(arg0, 1);
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338110;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0_2;
        if (temp_f0_2 > 180.0f) {
            fn_80067FD8(arg0, 3);
        }
        return;
    }
}
