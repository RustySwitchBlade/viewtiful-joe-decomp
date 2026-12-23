#include "game.h"

void PSVECCrossProduct(s32);
extern f64 lbl_802022B8[];

void fn_800EA4BC(void *arg0, void *arg1, void *arg2) {
    if (((fabs((*(f32 *)((u8 *)arg0 + 0x0))) < lbl_802022B8[0]) && (fabs((*(f32 *)((u8 *)arg0 + 0x4))) < lbl_802022B8[0]) && (fabs((*(f32 *)((u8 *)arg0 + 0x8))) < lbl_802022B8[0])) || ((fabs((*(f32 *)((u8 *)arg1 + 0x0))) < lbl_802022B8[0]) && (fabs((*(f32 *)((u8 *)arg1 + 0x4))) < lbl_802022B8[0]) && (fabs((*(f32 *)((u8 *)arg1 + 0x8))) < lbl_802022B8[0]))) {
        (*(f32 *)((u8 *)arg2 + 0x0)) = 0.0f;
        (*(f32 *)((u8 *)arg2 + 0x4)) = 1.0f;
        (*(f32 *)((u8 *)arg2 + 0x8)) = 0.0f;
        return;
    }
    PSVECCrossProduct(arg0);
}
