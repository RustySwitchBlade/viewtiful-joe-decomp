#include "game.h"

s32 fn_800A1C74(s32, s32, s32);
void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
void fn_8019CAC0();
extern u8 lbl_8021DE3C[];
extern u8 lbl_8021DF60[];

typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x28]; u8 v90; u8 pad91[0x6F]; f32 v100; u8 pad104[0x57]; u8 v15B; u8 pad15C[0x104]; f32 v260; u8 pad264[0x70]; f32 v2D4; u8 pad2D8[0x4D0]; s32 v7A8; u8 pad7AC[0x3B]; u8 v7E7; s32 v7E8; f32 v7EC; f32 v7F0; u8 pad7F4[0x3C]; u8 v830; u8 pad831[0x7AF]; s32 vFE0; u8 padFE4[0x84]; s32 v1068; } View0;
typedef struct View1 { u8 pad0[0xA1C]; s32 vA1C; } View1;
void fn_800A7C80(void *arg0) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f13;
    s32 temp_r0_2;
    u16 temp_r0;
    u8 temp_r10;
    void *temp_r10_2;
    register s32 fe0 asm("r3");

    temp_f11 = lbl_803381B0->value52484;
    ((View0 *)arg0)->v100 = (f32) lbl_803381B0->value52478;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r10 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r10 == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            if (!(((View0 *)arg0)->v7A8 & 0x20)) {
                temp_f13 = ((View0 *)arg0)->v7EC - (temp_f11 * 1.8f);
                ((View0 *)arg0)->v7EC = temp_f13;
                if (temp_f13 < -22.0f) {
                    ((View0 *)arg0)->v7EC = (f32) -22.0f;
                }
                temp_f12 = ((View0 *)arg0)->v2D4;
                temp_f0 = (((View0 *)arg0)->v7EC * temp_f11) + ((View0 *)arg0)->v64;
                ((View0 *)arg0)->v64 = temp_f0;
                if (temp_f0 < temp_f12) {
                    ((View0 *)arg0)->v260 = temp_f12;
                    ((View0 *)arg0)->v7E8 = (s32) temp_r10;
                    ((View0 *)arg0)->v7EC = (f32) 0.0f;
                    ((View0 *)arg0)->v7F0 = (f32) 0.0f;
                    ((View0 *)arg0)->v64 = temp_f12;
                    ((View0 *)arg0)->v7E7 = temp_r10;
                }
            }
            if (!(lbl_803381B0->flagsA80 & 0x2000)) {
                ((void (**)(void *))lbl_8021DE3C)[((View0 *)arg0)->v90](arg0);
            } else {
                goto block_11;
            }
        } else {
block_11:
            ((View0 *)arg0)->v830 = 0;
        }
    } else if ((s32) temp_r10 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_2 = ((View0 *)arg0)->v7A8;
    if (temp_r0_2 < 0) {
        fe0 = ((View0 *)arg0)->vFE0;
        if (fe0 != 0) {
            fn_8019CAC0();
            ((View0 *)arg0)->vFE0 = 0;
        }
        if (fn_800A1C74(arg0, 0xA4, 1) == 0) {
            temp_r10_2 = ((View0 *)arg0)->v1068;
            ((View1 *)temp_r10_2)->vA1C = (s32) (((View1 *)temp_r10_2)->vA1C & 0xFFFFFFFE);
            lbl_803381B0->value1BBC = 0.0f;
            lbl_803381B0->value1BC8 = 0.0f;
            lbl_803381B0->flagsA78 &= 0xFF7FFFFF;
        }
        fn_800A402C(arg0);
        return;
    }
    if (!(temp_r0_2 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021DF60);
    }
    fn_800DD4C4(arg0);
}
