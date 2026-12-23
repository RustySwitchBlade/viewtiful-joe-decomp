#include "game.h"


typedef struct View0 { u8 pad0[0x78]; f32 v78; f32 v7C; f32 v80; u8 pad84[0x8]; s32 v8C; u8 pad90[0x2]; u8 v92; u8 pad93[0x11]; f32 vA4; u8 padA8[0x1CF]; u8 v277; u8 pad278[0x530]; s32 v7A8; } View0;
void fn_800A58B0(void *arg0) {
    register s32 var_r0 asm("r0");
    register u8 temp_r9 asm("r9");
    u8 var_r0_2;
    register u8 var_r9 asm("r9");

    ((View0 *)arg0)->vA4 = (f32) (((View0 *)arg0)->vA4 + lbl_803381B0->value52484);
    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        var_r0 = ((View0 *)arg0)->v8C & 0xFFFFFFFB;
    } else {
        var_r0 = ((View0 *)arg0)->v8C | 4;
    }
    ((View0 *)arg0)->v8C = var_r0;
    __asm__ volatile("" ::: "memory");
    temp_r9 = ((View0 *)arg0)->v92;
    switch ((s32) temp_r9) {
    case 0:
        var_r0_2 = temp_r9 + 1;
        var_r9 = 0x64;
        ((View0 *)arg0)->v92 = var_r0_2;
        ((View0 *)arg0)->v277 = var_r9;
        return;
    case 1:
        if ((((View0 *)arg0)->v277) <= 9U) {
            var_r0_2 = temp_r9 + 1;
            var_r9 = 0;

            ((View0 *)arg0)->v92 = var_r0_2;
            ((View0 *)arg0)->v277 = var_r9;
            return;
        }
        ((View0 *)arg0)->v277 = (u8) ((((View0 *)arg0)->v277) - 0xA);
        ((View0 *)arg0)->v78 = (f32) (((View0 *)arg0)->v78 + 0.1f);
        ((View0 *)arg0)->v7C = (f32) (((View0 *)arg0)->v7C + 0.1f);
        ((View0 *)arg0)->v80 = (f32) (((View0 *)arg0)->v80 + 0.1f);
        return;
    case 2:
        ((View0 *)arg0)->v7A8 = (s32) (((View0 *)arg0)->v7A8 | 0x80000000);
        return;
    }
}
