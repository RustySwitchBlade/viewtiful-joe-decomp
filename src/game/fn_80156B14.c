#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80156B14(void) {
    void *var_r31;

    lbl_803381B0->flagsA70 |= 0x200;
    var_r31 = (*(s32 *)((u8 *)lbl_803381B0 + 0x4));
    if (var_r31 < (u32) (var_r31 + ((*(s32 *)((u8 *)lbl_803381B0 + 0x38)) * 0x1270))) {
        do {
            if (((*(s32 *)((u8 *)var_r31 + 0x8C)) & 1) && ((s32) (*(u8 *)((u8 *)var_r31 + 0x94)) == 0x8D) && ((*(s32 *)((u8 *)var_r31 + 0xB7C)) & 0x1E0000) && ((s32) (*(u8 *)((u8 *)var_r31 + 0x90)) == 1)) {
                fn_800FE8C0(var_r31, 3, 0);
            }
            var_r31 += 0x1270;
        } while (var_r31 < (void *) ((*(s32 *)((u8 *)lbl_803381B0 + 0x4)) + ((*(s32 *)((u8 *)lbl_803381B0 + 0x38)) * 0x1270)));
    }
}
