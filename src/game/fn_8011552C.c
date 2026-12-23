#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
s32 fn_8018B66C(s32);

typedef struct View0 { u8 pad0[0xF4]; s32 vF4; u8 padF8[0x8]; s32 v100; u8 pad104[0x14]; s32 v118; u8 pad11C[0x28]; s32 v144; u8 pad148[0x18]; u8 v160; u8 pad161[0x41B]; u8 v57C; u8 pad57D[0x543]; s32 vAC0; u8 padAC4[0x519FC]; f32 v524C0; f32 v524C4; f32 v524C8; f32 v524CC; f32 v524D0; f32 v524D4; } View0;
typedef struct View1 { u8 pad0[0x9F0]; f32 v9F0; u8 pad9F4[0x20]; s32 vA14; } View1;
void fn_8011552C(void) {
    s32 temp_r0;
    void *temp_r3;

    if (!(((View0 *)lbl_803381B0)->v118 & 0x400)) {
        fn_800F47C8(-1, 7, 0x26, 0, 1, 0x01000202, 0, 0.0f, 2100.0f, 5.0f, 700.0f);
    }
    temp_r3 = fn_8009F3C4(-1, 0x6B707, 0x8A, 4, 0, 0.0f, 0.0f, 300.0f, 3800.0f, 0x01000202, 0xFF, 0);
    if (temp_r3 != NULL) {
        ((View1 *)temp_r3)->vA14 = (s32) (((View1 *)temp_r3)->vA14 | 0x20000000);
        ((View1 *)temp_r3)->v9F0 = (f32) 1000.0f;
    }
    if ((fn_8018B66C((s8) ((View0 *)lbl_803381B0)->v160) == 0) && !(((View0 *)lbl_803381B0)->v100 & 0x20000000)) {
        ((View0 *)lbl_803381B0)->vF4 = (s32) (((View0 *)lbl_803381B0)->vF4 & 0xFFFFFFFB);
    }
    ((View0 *)lbl_803381B0)->v524C0 = (f32) 0.0f;
    ((View0 *)lbl_803381B0)->v524C4 = (f32) 0.0f;
    ((View0 *)lbl_803381B0)->v524C8 = (f32) 0.0f;
    ((View0 *)lbl_803381B0)->v524CC = (f32) 0.0f;
    ((View0 *)lbl_803381B0)->v524D0 = (f32) 0.0f;
    ((View0 *)lbl_803381B0)->v524D4 = (f32) 0.0f;
    if (!(((View0 *)lbl_803381B0)->v144 & 0x08000000)) {
        if (((View0 *)lbl_803381B0)->v118 & 0x400) {
            if ((s32) ((View0 *)lbl_803381B0)->v57C != 3) {
                fn_8012A0E4(0, 0);
            } else {
                fn_8012A0E4(0, 0xA);
            }
        }
    } else {
        fn_8012A0E4(0, 8);
    }
    temp_r0 = ((View0 *)lbl_803381B0)->vAC0 | 8;
    ((View0 *)lbl_803381B0)->vAC0 = temp_r0;
    if (((View0 *)lbl_803381B0)->v144 & 0x04000000) {
        ((View0 *)lbl_803381B0)->vAC0 = (s32) (temp_r0 | 0x08000000 | 0x80);
    }
}
