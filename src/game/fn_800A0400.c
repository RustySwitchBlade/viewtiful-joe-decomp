#include "game.h"

void fn_800A0400(void) {
    void *temp_r11;

    temp_r11 = (*(s32 *)((u8 *)lbl_803381B0 + 0x4));
    if ((*(s32 *)((u8 *)temp_r11 + 0x8C)) & 1) {
        lbl_803381B0->flagsA8C &= 0xFFFFDFFF;
        (*(s32 *)((u8 *)temp_r11 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)temp_r11 + 0x7A8)) | 0x80000000);
    }
}
