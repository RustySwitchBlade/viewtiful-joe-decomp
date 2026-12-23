#include "game.h"

void fn_800FE8D8(s32, s32, s32, s32, s32);

void fn_8018AA64(void *arg0, s32 arg1) {
    if (!(lbl_803381B0->flagsA70 & 0x8000) || ((s32) (*(u8 *)((u8 *)arg0 + 0x97)) != 1)) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x40000 | 0xB006) & 0xFF7FFFFF);
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x7A8)) | 1) & 0xFFFFFFCF);
        (*(s32 *)((u8 *)arg0 + 0x178)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x178)) & 0xFDFFFFFF);
        (*(f32 *)((u8 *)arg0 + 0x190)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
        (*(f32 *)((u8 *)arg0 + 0x104)) = (f32) 1.0f;
        (*(u16 *)((u8 *)arg0 + 0x2C8)) = 0;
        (*(s32 *)((u8 *)arg0 + 0x2C4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x2C4)) & 0xFFFBFFFF);
        if (arg1 == 1) {
            fn_800FE8D8(arg0, 1, 0, 0, 0);
        }
        if (arg1 == 2) {
            fn_800FE8D8(arg0, 3, 0, 0, 0);
        }
    }
}
