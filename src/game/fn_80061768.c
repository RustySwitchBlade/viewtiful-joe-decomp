#include "game.h"

s32 fn_800A0780(s32, s32);
void fn_800A1198(s32);
void *fn_800A1FE0(s32, s32);
void *fn_800A2080(s32, s32);
void fn_800F947C(s32, s32, s32);
void fn_80129D10(s32, s32);
extern f32 lbl_801FB30C[];

void fn_80061768(void *arg0) {
    register u8 temp_r0 asm("r0");
    register u8 temp_r9 asm("r9");
    register u8 var_r11 asm("r11");
    void *var_r3;

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        var_r3 = fn_800A1FE0(arg0, 0);
    } else {
        var_r3 = fn_800A2080(arg0, 0);
    }
    fn_80129D10(0, 0x6F);
    if (var_r3 != NULL) {
        (*(f32 *)((u8 *)var_r3 + 0x44)) = (f32) ((*(f32 *)((u8 *)var_r3 + 0x44)) + lbl_801FB30C[0]);
    }
    var_r11 = (*(u8 *)((u8 *)arg0 + 0x95));
    if (var_r11 > 9U) {
        if (var_r11 > 0xFU) {
            do {
                temp_r9 = var_r11 - 0x10;
                temp_r0 = temp_r9;
                var_r11 = temp_r9;
            } while (temp_r0 > 0xFU);
            (*(u8 *)((u8 *)arg0 + 0x95)) = temp_r9;
        }
        if (fn_800A0780(arg0, (*(u8 *)((u8 *)arg0 + 0x95))) != 0) {
            fn_800F947C(0, arg0 + 0x60, (*(u8 *)((u8 *)arg0 + 0x831)));
        }
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    fn_800A1198(arg0);
}
