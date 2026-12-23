#include "game.h"

void fn_800036B8(s32 arg0, f32 farg0) {
    void *held;
    lbl_803381B0->pad4[0xDC] = arg0;
    held = lbl_803381B0;
    lbl_803381B0->flagsA78 &= 0xF7FFFFFF;
    (*(volatile f32 *)((u8 *)held + 0x1C00)) = farg0;
    (*(volatile f32 *)((u8 *)held + 0x1BFC)) = farg0;
}
