#include "game.h"

extern s32 lbl_8026E910[];

void fn_800D81CC(s32 arg0) {
    s32 temp_r0;
    s32 temp_r7;
    void *temp_r10;
    void *temp_r8;

    temp_r10 = lbl_8026E910[arg0];
    temp_r8 = (*(s32 *)((u8 *)lbl_803381B0 + 0xC90));
    temp_r0 = *(s32 *)(*(s32 *)((u8 *)temp_r10 + 0xC));
    (*(s32 *)((u8 *)temp_r8 + 0x4)) = temp_r0;
    temp_r7 = temp_r0 * 0x1C;
    (*(s32 *)((u8 *)temp_r8 + 0xC)) = (s32) (*(s32 *)((u8 *)((*(s32 *)((u8 *)temp_r10 + 0xC)) + temp_r7) + 0x4));
    (*(s32 *)((u8 *)temp_r8 + 0x8)) = (void *) ((*(s32 *)((u8 *)temp_r10 + 0xC)) + 4);
    (*(s32 *)((u8 *)temp_r8 + 0x10)) = (void *) ((*(s32 *)((u8 *)temp_r10 + 0xC)) + temp_r7 + 8);
}
