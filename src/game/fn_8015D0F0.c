#include "game.h"

void PSMTXRotRad(u8 *, s32, f32);
s32 fn_800DF83C(s32, s32, s32);
void fn_8019CE70(s32);

typedef struct View0 { u8 pad0[0x90]; u8 v90; } View0;
typedef struct View1 { u8 pad0[0x128]; s32 v128; u8 pad12C[0x18]; s32 v144; u8 pad148[0x1C8C]; s32 v1DD4; u8 pad1DD8[0x58]; s32 v1E30; } View1;
void fn_8015D0F0(void *arg0) {
    u8 temp_r0;

    temp_r0 = ((View0 *)arg0)->v90;
    switch ((s32) temp_r0) {
    case 0:
        if (((View1 *)lbl_803381B0)->v128 & 0x20000000) {
            ((View1 *)lbl_803381B0)->v144 = (s32) (((View1 *)lbl_803381B0)->v144 | 0x80000000);
        }
        if (((View1 *)lbl_803381B0)->v128 & 0x40000000) {
            fn_8019CE70(((View1 *)lbl_803381B0)->v1DD4);
            ((View1 *)lbl_803381B0)->v1DD4 = fn_800DF83C(((View1 *)lbl_803381B0)->v1E30, 0, -2);
            PSMTXRotRad(&lbl_803381B0->pad1DD0[0x2C], 0x7A, 3.1415927f);
        }
        ((View0 *)arg0)->v90 = (u8) (((View0 *)arg0)->v90 + 1);
        return;
    case 1:
        if ((s32) ((View1 *)lbl_803381B0)->v144 < 0) {
            ((View1 *)lbl_803381B0)->v128 = (s32) (((View1 *)lbl_803381B0)->v128 | 0x20000000);
        }
        return;
    }
}
