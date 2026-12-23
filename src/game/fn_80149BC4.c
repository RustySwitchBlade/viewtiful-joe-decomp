#include "game.h"

void *fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_80208320[];
extern f32 lbl_80208324[];
extern f32 lbl_80208328[];
extern f32 lbl_8020832C[];
extern f32 lbl_80208330[];
extern f32 lbl_80208334[];
extern f32 lbl_80208338[];

void fn_80149BC4(void *arg0) {
    register f32 var_f0 asm("fr0");
    f32 var_f0_2;
    f32 var_f0_3;
    register void *temp_r3 asm("r3");
    void *temp_r3_2;
    void *temp_r3_3;

    var_f0 = lbl_80208320[0];
    if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) < 0) {
        var_f0 = lbl_80208324[0];
    }
    temp_r3 = fn_800F47C8(-1, 0x40047, 0x1C, 0, 1, 0x01000202, 0, lbl_80208328[0], lbl_80208320[0], var_f0 + lbl_80208320[0], lbl_8020832C[0]);
    (*(s32 *)((u8 *)arg0 + 0xD8)) = temp_r3;
    if ((temp_r3 != NULL) && ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) < 0)) {
        (*(u8 *)((u8 *)temp_r3 + 0x91)) = 2;
    }
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000) {
        var_f0_2 = lbl_80208324[0];
    } else {
        var_f0_2 = lbl_80208320[0];
    }
    temp_r3_2 = fn_800F47C8(-1, 0x40047, 0x23, 1, 0xF, 0x01000202, 0, lbl_80208328[0], lbl_80208320[0], var_f0_2 + lbl_80208324[0], lbl_80208330[0]);
    (*(s32 *)((u8 *)arg0 + 0xDC)) = temp_r3_2;
    if ((temp_r3_2 != NULL) && ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000)) {
        (*(u8 *)((u8 *)temp_r3_2 + 0x91)) = 2;
    }
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x20000000) {
        var_f0_3 = lbl_80208324[0];
    } else {
        var_f0_3 = lbl_80208320[0];
    }
    temp_r3_3 = fn_800F47C8(-1, 0x40047, 0x1C, 2, 0x100, 0x01000202, 0, lbl_80208328[0], lbl_80208320[0], var_f0_3 + lbl_80208334[0], lbl_8020832C[0]);
    (*(s32 *)((u8 *)arg0 + 0xE0)) = temp_r3_3;
    if ((temp_r3_3 != NULL) && ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x20000000)) {
        (*(u8 *)((u8 *)temp_r3_3 + 0x91)) = 2;
    }
    (*(s32 *)((u8 *)arg0 + 0xE4)) = fn_800F47C8(-1, 0x40047, 0x23, 3, 0x600, 0x01000202, 0, lbl_80208328[0], lbl_80208320[0], lbl_80208338[0], lbl_80208330[0]);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
