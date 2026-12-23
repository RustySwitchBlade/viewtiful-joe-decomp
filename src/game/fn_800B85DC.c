#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern u8 lbl_8021EA14[];
extern u8 lbl_8021EA30[];
extern u8 lbl_8021EA68[];
extern u8 lbl_8021EAA0[];

typedef struct View0 { u8 pad0[0x60]; f32 v60; f32 v64; u8 pad68[0x28]; u8 v90; u8 pad91[0x6F]; f32 v100; u8 pad104[0x57]; u8 v15B; u8 pad15C[0x104]; f32 v260; u8 pad264[0x70]; f32 v2D4; u8 pad2D8[0x4D0]; s32 v7A8; u8 pad7AC[0x3B]; u8 v7E7; s32 v7E8; f32 v7EC; f32 v7F0; u8 pad7F4[0x3C]; u8 v830; } View0;
void fn_800B85DC(void *arg0) {
    s32 temp_r0_2;
    s32 temp_r10;
    u16 temp_r0;
    u8 temp_r9;

    ((View0 *)arg0)->v100 = (f32) lbl_803381B0->value52478;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r9 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r9 == 0) {
        temp_r10 = ((View0 *)arg0)->v7A8 & 0x40;
        if (temp_r10 == 0) {
            if (((View0 *)arg0)->v64 < (((View0 *)arg0)->v2D4)) {
                ((View0 *)arg0)->v7F0 = (f32) 0.0f;
                ((View0 *)arg0)->v7E7 = temp_r9;
                ((View0 *)arg0)->v260 = (((View0 *)arg0)->v2D4);
                ((View0 *)arg0)->v64 = (((View0 *)arg0)->v2D4);
                __asm__ volatile("" ::: "memory");
                ((View0 *)arg0)->v7E8 = (s32) temp_r9;
                ((View0 *)arg0)->v7EC = (f32) 0.0f;
            }
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021EA14)[((View0 *)arg0)->v90](arg0);
        } else {
            ((View0 *)arg0)->v830 = 0;
        }
        ((View0 *)arg0)->v60 = (f32) 0.0f;
    } else if ((s32) temp_r9 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_2 = ((View0 *)arg0)->v7A8;
    if (temp_r0_2 < 0) {
        fn_800A402C(arg0);
        return;
    }
    if (!(temp_r0_2 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021EA30);
        fn_800DD9A0(arg0, lbl_8021EA68);
        fn_800DD9A0(arg0, lbl_8021EAA0);
    }
    fn_800DD4C4(arg0);
}
