#include "game.h"


void fn_800ED040(void *arg0) {
    register f32 temp_f0 asm("fr0");
    f32 temp_f0_2;
    register f32 temp_f13 asm("fr13");
    f32 temp_f13_2;
    register f32 var_f0 asm("fr0");
    f32 var_f0_2;
    register u8 temp_r11 asm("r11");

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r11) {
    case 0:
        if (lbl_803381B0->flagsA90 & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x91)) = 1U;
            return;
        }
        return;
    case 1:
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7B0));
        if (temp_f13 < 1.15f) {
            var_f0 = temp_f13 + 0.02f;
block_12:
            (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0;
        } else {
            { register u8 next asm("r0"); next = temp_r11 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x64)) - (*(f32 *)((u8 *)arg0 + 0x7B0)));
        return;
    case 2:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x7B0));
        if (temp_f0 > 0.02f) {
            var_f0 = temp_f0 - 0.02f;
        } else {
            var_f0 = 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x91)) = 0U;
        }
        goto block_12;
    case 3:
        temp_f13_2 = (*(f32 *)((u8 *)arg0 + 0x7B0));
        if (temp_f13_2 < 1.15f) {
            var_f0_2 = temp_f13_2 + 0.02f;
block_20:
            (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0_2;
        } else {
            { register u8 next asm("r0"); next = temp_r11 + 1; (*(u8 *)((u8 *)arg0 + 0x91)) = next; }
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x64)) + (*(f32 *)((u8 *)arg0 + 0x7B0)));
        return;
    case 4:
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0x7B0));
        if (temp_f0_2 > 0.02f) {
            var_f0_2 = temp_f0_2 - 0.02f;
        } else {
            var_f0_2 = 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x91)) = 0U;
        }
        goto block_20;
    }
}
