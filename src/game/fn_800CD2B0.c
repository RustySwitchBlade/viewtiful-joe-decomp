#include "game.h"


void fn_800CD2B0(s32 arg0) {
    f32 temp_f0;
    f32 temp_f13;
    void *temp_r3;
    void *temp_r8;

    temp_r3 = arg0 + 0x114;
    temp_r8 = (*(s32 *)((u8 *)lbl_803381B0 + 0x30)) + ((*(s16 *)((u8 *)temp_r3 + 0x2C)) * 0x120);
    if ((*(s32 *)((u8 *)temp_r8 + 0x8C)) & 2) {
        temp_f13 = (*(f32 *)((u8 *)temp_r3 + 0x30)) - 4.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x30)) = temp_f13;
        temp_f0 = (f32) (f64) (*(s16 *)((u8 *)temp_r8 + 0xB6)) * 48.0f;
        if (temp_f13 < temp_f0) {
            (*(f32 *)((u8 *)temp_r3 + 0x30)) = temp_f0;
        }
    }
}
