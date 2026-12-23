#include "game.h"

s32 fn_8009FCA0(s32, s32);
s32 fn_8018AFE0(s32);
extern u8 lbl_80225CB0[];

void fn_800F4AF0(void) {
    void *var_r31;

    var_r31 = (*(s32 *)((u8 *)lbl_803381B0 + 0x8));
    if (var_r31 < (u32) (var_r31 + ((*(s32 *)((u8 *)lbl_803381B0 + 0x3C)) * 0xA88))) {
        do {
            if (((s32) ((*(s32 *)((u8 *)var_r31 + 0x8C)) & 3) == 3) && (fn_8009FCA0(var_r31, 2) == 0) && (fn_8018AFE0(var_r31) == 0)) {
                ((void (**)(void *))lbl_80225CB0)[(*(u8 *)((u8 *)var_r31 + 0x9A))](var_r31);
                if ((*(s32 *)((u8 *)var_r31 + 0x8C)) & 0x40000000) {
                    (*(s32 *)((u8 *)var_r31 + 0x2C4)) = (s32) ((*(s32 *)((u8 *)var_r31 + 0x2C4)) | 0x20000);
                }
                if ((s32) (*(s32 *)((u8 *)var_r31 + 0x8C)) < 0) {
                    (*(s32 *)((u8 *)var_r31 + 0x2C4)) = (s32) ((*(s32 *)((u8 *)var_r31 + 0x2C4)) | 0x40000);
                }
            }
            var_r31 += 0xA88;
        } while (var_r31 < (void *) ((*(s32 *)((u8 *)lbl_803381B0 + 0x8)) + ((*(s32 *)((u8 *)lbl_803381B0 + 0x3C)) * 0xA88)));
    }
    if (lbl_803381B0->flagsA8C & 0x100000) {
        lbl_803381B0->flagsA98 &= 0xFEFFFFFF;
    }
    if (lbl_803381B0->flagsA8C & 0x200000) {
        lbl_803381B0->flagsA98 &= 0xFFBFFFFF;
    }
    if (lbl_803381B0->flagsA8C & 0x400000) {
        lbl_803381B0->flagsA98 &= 0xFF7FFFFF;
    }
}
