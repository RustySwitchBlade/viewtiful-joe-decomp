#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern f32 lbl_801FF4B0[];
extern u8 lbl_8021E258[];

typedef struct View0 { u8 pad0[0x60]; f32 v60; f32 v64; u8 pad68[0x28]; u8 v90; u8 pad91[0x6F]; f32 v100; u8 pad104[0x57]; u8 v15B; u8 pad15C[0x104]; f32 v260; u8 pad264[0x7C]; f32 v2E0; u8 pad2E4[0x4C4]; s32 v7A8; u8 pad7AC[0x84]; u8 v830; } View0;
void fn_800AC5D4(void *arg0) {
    f32 temp_f13;
    u16 temp_r0;
    u8 temp_r11;

    ((View0 *)arg0)->v100 = (f32) lbl_803381B0->value52478;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r11 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r11 == 0) {
        f32 y = ((View0 *)arg0)->v64;
        temp_f13 = ((View0 *)arg0)->v2E0;
        if (y > temp_f13) {
            ((View0 *)arg0)->v64 = temp_f13;
            __asm__ volatile("" ::: "memory");
            ((View0 *)arg0)->v260 = temp_f13;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021E258)[((View0 *)arg0)->v90](arg0);
        } else {
            ((View0 *)arg0)->v830 = temp_r11;
        }
        if (((View0 *)arg0)->v7A8 & 1) {
            ((View0 *)arg0)->v60 = (f32) lbl_801FF4B0[0];
        }
    } else if ((s32) temp_r11 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) ((View0 *)arg0)->v7A8 < 0) {
        fn_800A402C(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
