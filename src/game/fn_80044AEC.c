#include "game.h"

void fn_80018CF0(s32, s32, s32);
void fn_800A26D0(s32);
void fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);
s32 fn_8019D630(void);

typedef struct View0 { u8 pad0[0x70]; f32 v70; u8 pad74[0x18]; s32 v8C; u8 pad90[0x2]; u8 v92; u8 pad93[0x715]; s32 v7A8; u8 pad7AC[0x28]; u8 v7D4; u8 pad7D5[0x7]; f32 v7DC; f32 v7E0; u8 pad7E4[0x8]; f32 v7EC; u8 pad7F0[0x40]; u8 v830; u8 pad831[0x77B]; s16 vFAC; u8 padFAE[0x93]; u8 v1041; } View0;
void fn_80044AEC(void *arg0) {
    f32 temp_f0;
    f32 temp_f31;
    f32 var_f0;
    u8 temp_r0;

    temp_r0 = ((View0 *)arg0)->v92;
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        ((View0 *)arg0)->v7D4 = 1;
        if (fn_8019D630() & 1) {
            fn_800E348C(arg0, 0x23, 0, 1, 3);
        } else {
            fn_800E348C(arg0, 0x24, 0, 1, 3);
        }
        if ((s32) ((View0 *)arg0)->v1041 == 1) {
            fn_800A26D0(arg0);
        }
        ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x9000);
        ((View0 *)arg0)->v7A8 = (s32) (((View0 *)arg0)->v7A8 & 0xFFFFFFEF);
        ((View0 *)arg0)->v830 = 0;
        if (((View0 *)arg0)->v70 < 1.5707964f) {
            var_f0 = 0.0f;
        } else {
            var_f0 = 3.1415927f;
        }
        ((View0 *)arg0)->v70 = var_f0;
        __asm__ volatile("" ::: "memory");
        ((View0 *)arg0)->v92 = (u8) (((View0 *)arg0)->v92 + 1);

    case 1:
        ((View0 *)arg0)->v7E0 = (f32) 30.0f;

    case 2:
        fn_800E36CC(arg0);
        ((View0 *)arg0)->v7EC = (f32) (temp_f31 * 1.8f);
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            ((View0 *)arg0)->v92 = 1U;
            ((View0 *)arg0)->v7E0 = (f32) 30.0f;
        } else {
            ((View0 *)arg0)->v92 = 2U;
        }
        temp_f0 = ((View0 *)arg0)->v7E0 - temp_f31;
        ((View0 *)arg0)->v7E0 = temp_f0;
        if ((temp_f0 <= 0.0f)) {
            if ((s16) ((View0 *)arg0)->vFAC <= 0) {
                fn_800FE8C0(arg0, 3, 0);
            } else if ((((View0 *)arg0)->v7DC <= 0.0f)) {
                fn_800FE8C0(arg0, 1, 1);
            } else {
                fn_800FE8C0(arg0, 1, 7);
            }
        }
        fn_80018CF0(arg0, 1, 1);
        return;
    }
}
