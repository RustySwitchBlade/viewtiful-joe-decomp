#include "game.h"

void fn_800D75D4(s32 arg0) {
    register s16 temp_r9 asm("r9");
    s32 temp_r0;
    void *temp_r11;
    void *var_r8;

    var_r8 = (*(s32 *)((u8 *)lbl_803381B0 + 0x30));
    if (var_r8 < (u32) (var_r8 + ((*(s32 *)((u8 *)lbl_803381B0 + 0x64)) * 0x120))) {
        do {
            if (((s32) ((*(s32 *)((u8 *)var_r8 + 0x8C)) & 3) == 3) && ((s32) (*(u8 *)((u8 *)var_r8 + 0x94)) == arg0)) {
                if ((*(s32 *)((u8 *)var_r8 + 0xBC)) & 1) {
                    temp_r9 = (*(u16 *)((u8 *)var_r8 + 0xB4)) - 1;
                    (*(u16 *)((u8 *)var_r8 + 0xB4)) = (u16) temp_r9;
                    if (temp_r9 <= 0) {
                        (*(u16 *)((u8 *)var_r8 + 0xB4)) = 0U;
                        (*(u8 *)((u8 *)var_r8 + 0x90)) = 2;
                    }
                } else {
                    temp_r11 = var_r8 + 0xD6;
                    temp_r0 = (s8) (*(u8 *)((u8 *)lbl_803381B0 + 0xF1)) * 2;
                    *(u16 *)((u8 *)temp_r11 + temp_r0) = *(u16 *)((u8 *)temp_r11 + temp_r0) - 1;
                }
            }
            var_r8 += 0x120;
        } while (var_r8 < (void *) ((*(s32 *)((u8 *)lbl_803381B0 + 0x30)) + ((*(s32 *)((u8 *)lbl_803381B0 + 0x64)) * 0x120)));
    }
}
