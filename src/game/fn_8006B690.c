#include "game.h"

void fn_80005378(s32, s32, f32);
void fn_8006C0B4(s32);
void fn_800A28EC(s32, s32);
void fn_800A3EB0(s32);
void fn_800DD4C4(s32);
void fn_80129E1C(s32, s32, s32);
void fn_8019C5C0(s32);
extern u8 lbl_80218DD8[];

typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x28]; u8 v90; u8 v91; u8 pad92[0x6E]; f32 v100; u8 pad104[0x57]; u8 v15B; u8 pad15C[0x104]; f32 v260; u8 pad264[0x70]; f32 v2D4; u8 pad2D8[0x8]; f32 v2E0; u8 pad2E4[0x4C4]; s32 v7A8; u8 pad7AC[0x3B]; u8 v7E7; s32 v7E8; f32 v7EC; f32 v7F0; } View0;
void fn_8006B690(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f13_2;
    f32 temp_f31;
    s32 temp_r9;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_f10 = lbl_803381B0->value52484;
    ((View0 *)arg0)->v100 = (f32) lbl_803381B0->value52478;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r0_2 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r0_2 == 0) {
        if (((View0 *)arg0)->v64 > (((View0 *)arg0)->v2E0)) {
            ((View0 *)arg0)->v64 = (((View0 *)arg0)->v2E0);
        }
        temp_f31 = temp_f10 * 1.8f;
        temp_f0 = ((View0 *)arg0)->v7EC - temp_f31;
        ((View0 *)arg0)->v7EC = temp_f0;
        if (temp_f0 < -20.0f) {
            ((View0 *)arg0)->v7EC = (f32) -20.0f;
        }
        temp_f0_2 = (((View0 *)arg0)->v7EC * temp_f10) + ((View0 *)arg0)->v64;
        temp_f13_2 = ((View0 *)arg0)->v2D4 + 160.0f;
        ((View0 *)arg0)->v64 = temp_f0_2;
        if ((temp_f0_2 <= temp_f13_2)) {
            if ((s32) ((View0 *)arg0)->v7E8 < 0) {
                temp_r9 = lbl_803381B0->flagsA70 & 0x08000000;
                if (temp_r9 == 0) {
                    fn_80129E1C(arg0, 2, temp_r9);
                }
                fn_80005378(2, 0xF, 20.0f);
            }
            temp_f0_3 = ((View0 *)arg0)->v2D4 + 160.0f;
            ((View0 *)arg0)->v260 = temp_f0_3;
            ((View0 *)arg0)->v7E8 = 0;
            ((View0 *)arg0)->v64 = temp_f0_3;
            if (((s32) ((View0 *)arg0)->v91 == 0) && (((View0 *)arg0)->v7EC != -temp_f31)) {
                fn_8006C0B4(arg0);
            }
            ((View0 *)arg0)->v7EC = (f32) 0.0f;
            ((View0 *)arg0)->v7F0 = (f32) 0.0f;
            ((View0 *)arg0)->v7E7 = 0;
        } else if ((temp_f0_2 - temp_f13_2) > 10.0f) {
            ((View0 *)arg0)->v7E8 = 0x80000000;
        }
        ((void (**)(void *))lbl_80218DD8)[((View0 *)arg0)->v90](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) ((View0 *)arg0)->v7A8 < 0) {
        fn_8019C5C0(arg0);
        return;
    }
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
