#include "game.h"

void fn_80003568();
void fn_800658AC(s32);
void fn_800658EC(s32);
void fn_800A28EC(s32, s32);
void fn_800A3E60(s32, s32, s32);
void fn_800A3EB0(s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_8019C5C0(s32);
extern u8 lbl_80218114[];
extern u8 lbl_80218504[];
extern f32 lbl_8033810C;

typedef struct View0 { u8 pad0[0x64]; f32 v64; u8 pad68[0x28]; u8 v90; u8 pad91[0xCA]; u8 v15B; u8 pad15C[0x178]; f32 v2D4; u8 pad2D8[0x8]; f32 v2E0; u8 pad2E4[0x4C4]; s32 v7A8; u8 pad7AC[0x40]; f32 v7EC; u8 pad7F0[0x860]; u16 v1050; u8 pad1052[0xE]; s32 v1060; s32 v1064; s32 v1068; s32 v106C; s32 v1070; s32 v1074; } View0;
void fn_800619F0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    u16 temp_r0;
    u8 temp_r0_2;

    lbl_8033810C = lbl_803381B0->value52484;
    ((View0 *)arg0)->v1050 = 0x64;
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        ((View0 *)arg0)->v15B = (u8) temp_r0;
    }
    temp_r0_2 = ((View0 *)arg0)->v15B;
    if ((s32) temp_r0_2 == 0) {
        temp_f0 = ((View0 *)arg0)->v7EC - (lbl_8033810C * 1.8f);
        ((View0 *)arg0)->v7EC = temp_f0;
        if (temp_f0 < -20.0f) {
            ((View0 *)arg0)->v7EC = (f32) -20.0f;
        }
        temp_f11 = ((View0 *)arg0)->v2E0;
        temp_f0_2 = (((View0 *)arg0)->v7EC * lbl_8033810C) + ((View0 *)arg0)->v64;
        ((View0 *)arg0)->v64 = temp_f0_2;
        if (temp_f0_2 > temp_f11) {
            ((View0 *)arg0)->v64 = temp_f11;
        }
        if ((((View0 *)arg0)->v64 <= (((View0 *)arg0)->v2D4))) {
            ((View0 *)arg0)->v64 = (((View0 *)arg0)->v2D4);
            ((View0 *)arg0)->v7EC = (f32) 0.0f;
        }
        ((void (**)(void *))lbl_80218504)[((View0 *)arg0)->v90](arg0);
        fn_800658EC(arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) ((View0 *)arg0)->v7A8 < 0) {
        fn_80003568();
        fn_800658AC(arg0);
        fn_8019C5C0(((View0 *)arg0)->v1060);
        fn_8019C5C0(((View0 *)arg0)->v1064);
        fn_8019C5C0(((View0 *)arg0)->v1068);
        fn_8019C5C0(((View0 *)arg0)->v106C);
        fn_8019C5C0(((View0 *)arg0)->v1070);
        fn_8019C5C0(((View0 *)arg0)->v1074);
        fn_800A402C(arg0);
        return;
    }
    fn_800A3E60(arg0, lbl_80218114, 0xF);
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
