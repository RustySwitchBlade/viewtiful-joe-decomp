#include "game.h"

void fn_80067D0C(s32);
void fn_80068610(s32, f32, f32);
s32 fn_800A3F44(s32, s32);
void fn_800FE8C0(s32, s32, s32);
s32 fn_80126AC0(u16, s32);
void fn_8012A688(s32, s32, s32, s32, s32);
void fn_8012A7CC(s32, s32, s32, s16);
extern f32 lbl_80338110;

void fn_80066BA0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f13;
    f32 var_f13_2;
    void *temp_r29;
    switch ((s32) (*(u8 *)((u8 *)arg0 + 0x92))) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        return;
    case 1:
        fn_800A3F44(arg0, 0xA);
        fn_80067D0C(arg0);
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x97) {
            temp_r29 = arg0 + 0xB50;
            fn_8012A688(temp_r29, 1, arg0, 0, 0);
            fn_8012A7CC(temp_r29, arg0 + 0x19C, 0x80, fn_80126AC0((u16) (s8) (*(u8 *)((u8 *)arg0 + 0x795)), 1));
        }
        var_f13 = (*(f32 *)((u8 *)arg0 + 0x70)) + 0.06981317f;
        (*(f32 *)((u8 *)arg0 + 0x70)) = var_f13;
        if ((var_f13 >= 3.1415927f)) {
            do {
                var_f13 -= 6.2831855f;
            } while ((var_f13 >= 3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = var_f13;
        }
        var_f13_2 = (*(f32 *)((u8 *)arg0 + 0x70));
        if ((var_f13_2 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13_2 + 6.2831855f;
                var_f13_2 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
        }
        fn_80068610(arg0, 0.0f, 0.5f);
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338110;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0_2;
        if (temp_f0_2 > 60.0f) {
            fn_800FE8C0(arg0, 1, 3);
        }
        return;
    }
}
