#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(u8, u8, u8);
void fn_800E348C(s32, s32, s32, s32, s32);
void fn_800E36CC(s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_8010F614(s32, s32, s32, s32);

typedef struct View0 { u8 pad0[0x64]; f32 v64; f32 v68; u8 pad6C[0x4]; f32 v70; u8 pad74[0x18]; s32 v8C; u8 pad90[0x2]; u8 v92; u8 pad93[0x1]; u8 v94; u8 v95; u8 pad96[0x22E]; s32 v2C4; u8 pad2C8[0xC]; f32 v2D4; u8 pad2D8[0x514]; f32 v7EC; } View0;
typedef struct View1 { s32 v0; } View1;
typedef struct View2 { u8 pad0[0x2C4]; s32 v2C4; } View2;
void fn_8010A044(void *arg0) {
    f32 var_f0;
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r9;

    temp_r0 = ((View0 *)arg0)->v92;
    ((View0 *)arg0)->v7EC = (f32) (lbl_803381B0->value52484 * 1.8f);
    switch ((s32) temp_r0) {
    case 0:
        ((View0 *)arg0)->v2C4 = (s32) (((View0 *)arg0)->v2C4 | 0x40000);
        temp_r9 = ((View1 *)lbl_803381B0)->v0;
        ((View2 *)temp_r9)->v2C4 = (s32) (((View2 *)temp_r9)->v2C4 | 0x40000);
        ((View0 *)arg0)->v64 = (f32) 170.0f;
        ((View0 *)arg0)->v68 = (f32) 30235.0f;
        ((View0 *)arg0)->v2D4 = (f32) 170.0f;
        fn_800050EC(0, 0, 0);
        fn_8010F614(arg0, 0, 1, 1);
        ((View0 *)arg0)->v95 = 3;
        ((View0 *)arg0)->v8C = (s32) (((View0 *)arg0)->v8C | 0x800000);
        if ((s32) ((View0 *)arg0)->v94 == 6) {
            fn_80004FF8(-359.5f, 173.72f, 412.8f, 0.04f, -0.74f, 1.0f);
            fn_800E348C(arg0, 0x49, 0, 0, 0);
            var_f0 = 0.0f;
        } else {
            temp_r0_2 = lbl_803381B0->resetArea[0x80];
            if ((s8) temp_r0_2 == 7) {
                fn_80004FF8(-196.0f, 220.0f, 113.62f, -0.1f, -1.12f, 320.0f);
                fn_800F93A4(arg0, 0x70, 0, 1, 0);
                var_f0 = -0.7853982f;
                __asm__ volatile("" ::: "memory");
            } else if ((s8) temp_r0_2 == 8) {
                fn_80004FF8(-196.0f, 220.0f, 113.62f, -0.1f, -1.12f, 320.0f);
                fn_800F93A4(arg0, 0x71, 0, 1, 0);
                var_f0 = -0.7853982f;
            } else {
                fn_80004FF8(-100.0f, 210.0f, 54.28f, -0.1f, -1.12f, 430.0f);
                fn_800F93A4(arg0, 0x82, 0, 1, 0);
                var_f0 = -1.5707964f;
            }
        }
        ((View0 *)arg0)->v70 = var_f0;
        __asm__ volatile("" ::: "memory");
        ((View0 *)arg0)->v92 = 1U;

    case 1:
        fn_800E36CC(arg0);
        return;
    }
}
