#include "game.h"


void fn_800587D0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f12;
    u16 temp_r10;
    u32 temp_r9;
    register u8 temp_r9_2 asm("r9");
    register u8 temp_r9_3 asm("r9");
    register u8 temp_r9_4 asm("r9");

    temp_r10 = (*(u16 *)((u8 *)arg0 + 0xA2));
    temp_f12 = lbl_803381B0->value52484;
    switch ((s16) temp_r10) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x9000);
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
        (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) 0.0f;
        (*(u16 *)((u8 *)arg0 + 0xA2)) = (u16) (temp_r10 + 1);

    case 1:
        temp_r9 = (*(u8 *)((u8 *)arg0 + 0x277)) + 3;
        (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9;
        if (!(temp_r9 & 0x80)) {
            (*(u8 *)((u8 *)arg0 + 0x277)) = 0xFFU;
        }
block_11:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xB0)) + temp_f12;
        (*(f32 *)((u8 *)arg0 + 0xB0)) = temp_f0;
        if ((temp_f0 >= 60.0f)) {
            (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) 0.0f;
            (*(u16 *)((u8 *)arg0 + 0xA2)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA2)) + 1);
            return;
        }
        return;
    case 2:
        temp_r9_2 = (*(u8 *)((u8 *)arg0 + 0x277)) - 3;
        (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9_2;
        if (temp_r9_2 <= 0x80U) {
            (*(u8 *)((u8 *)arg0 + 0x277)) = 0x80U;
        }
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0xB0)) + temp_f12;
        (*(f32 *)((u8 *)arg0 + 0xB0)) = temp_f0_2;
        if ((temp_f0_2 >= 60.0f)) {
            (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
            (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) 0.0f;
            (*(u16 *)((u8 *)arg0 + 0xA2)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA2)) + 1);
            return;
        }
        break;
    case 3:
        if ((lbl_803381B0->flagsAA4 & 0x40000000) != 0) {
            (*(u16 *)((u8 *)arg0 + 0xA2)) = 0U;
            return;
        }
        temp_r9_3 = (*(u8 *)((u8 *)arg0 + 0x277)) - 3;
        (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9_3;
        if (temp_r9_3 > 0x80U) {
            (*(u8 *)((u8 *)arg0 + 0x277)) = (lbl_803381B0->flagsAA4 & 0x40000000);
        }
        goto block_11;
    case 4:
        temp_r9_4 = (*(u8 *)((u8 *)arg0 + 0x277)) + 3;
        (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9_4;
        if (temp_r9_4 & 0x80) {
            (*(u8 *)((u8 *)arg0 + 0x277)) = 0x80U;
        }
        temp_f0_3 = (*(f32 *)((u8 *)arg0 + 0xB0)) + temp_f12;
        (*(f32 *)((u8 *)arg0 + 0xB0)) = temp_f0_3;
        if ((temp_f0_3 >= 60.0f)) {

            (*(u16 *)((u8 *)arg0 + 0xA2)) = 0U;
            return;
        }
        break;
    }
}
