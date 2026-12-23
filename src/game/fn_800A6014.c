#include "game.h"

void fn_800A0A24(s32, s32);
void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern u8 lbl_8021DB3C[];
extern u8 lbl_8021DB80[];

typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x28]; u8 v90; u8 pad91[0x6F]; f32 v100; u8 pad104[0x57]; u8 v15B; u8 pad15C[0x104]; f32 v260; u8 pad264[0x70]; f32 v2D4; u8 pad2D8[0x8]; f32 v2E0; u8 pad2E4[0x4C4]; s32 v7A8; u8 pad7AC[0x3B]; u8 v7E7; s32 v7E8; f32 v7EC; f32 v7F0; u8 pad7F4[0x3C]; u8 v830; } View0;
void fn_800A6014(void *arg0) {
    f32 temp_f12;
    f32 temp_f13_2;
    s32 temp_r0_3;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_f12 = lbl_803381B0->value52478;
    ((View0 *)arg0)->v100 = temp_f12;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r0_2 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r0_2 == 0) {
        if (((View0 *)arg0)->v64 > (((View0 *)arg0)->v2E0)) {
            ((View0 *)arg0)->v64 = (((View0 *)arg0)->v2E0);
            ((View0 *)arg0)->v260 = (((View0 *)arg0)->v2E0);
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000) && !(((View0 *)arg0)->v7A8 & 0x20)) {
            temp_f13_2 = ((View0 *)arg0)->v7EC - (temp_f12 * 1.8f);
            ((View0 *)arg0)->v7EC = temp_f13_2;
            if (temp_f13_2 < -22.0f) {
                ((View0 *)arg0)->v7EC = (f32) -22.0f;
            }
            ((View0 *)arg0)->v64 = (f32) ((((View0 *)arg0)->v7EC * temp_f12) + ((View0 *)arg0)->v64);
        }
        if (((View0 *)arg0)->v64 < (((View0 *)arg0)->v2D4)) {
            ((View0 *)arg0)->v260 = (((View0 *)arg0)->v2D4);
            ((View0 *)arg0)->v7E8 = 0;
            ((View0 *)arg0)->v7EC = (f32) 0.0f;
            ((View0 *)arg0)->v64 = (((View0 *)arg0)->v2D4);
            ((View0 *)arg0)->v7F0 = (f32) 0.0f;
            ((View0 *)arg0)->v7E7 = 0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021DB3C)[((View0 *)arg0)->v90](arg0);
        } else {
            ((View0 *)arg0)->v830 = 0;
        }
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_3 = ((View0 *)arg0)->v7A8;
    if (temp_r0_3 < 0) {
        fn_800FE8C0(arg0, 3, 0);
        return;
    }
    if (!(temp_r0_3 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021DB80);
    }
    fn_800DD4C4(arg0);
    fn_800A0A24(arg0, 0);
}
