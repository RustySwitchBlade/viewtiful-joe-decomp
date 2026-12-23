#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
extern s32 lbl_802C6304[];

void fn_80130C64(s32 arg0, s16 arg1, s32 arg2, s16 arg3, f32 farg0) {
    void *temp_r3;
    void *temp_r9;

    temp_r3 = fn_800C503C(0x12F, 0x2B, lbl_802C6304[0], 6);
    if (temp_r3 != NULL) {
        temp_r9 = temp_r3 + 0x114;
        (*(f32 *)((u8 *)temp_r3 + 0x40)) = (f32) -19.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x48)) = (f32) -4.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x44)) = (f32) 3.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x88)) = (f32) 0.01f;
        (*(u8 *)((u8 *)temp_r3 + 0xCA)) = 1;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = farg0;
        (*(u16 *)((u8 *)temp_r9 + 0x34)) = arg1;
        (*(u16 *)((u8 *)temp_r9 + 0x36)) = arg3;
        (*(u16 *)((u8 *)temp_r9 + 0x38)) = 6;
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
    }
}
