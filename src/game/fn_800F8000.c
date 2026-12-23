#include "game.h"

void fn_800DDA94(s32, s32, s32);
extern u8 lbl_8022628C[];

void fn_800F8000(void *arg0) {
    s32 *temp_r9;

    (*(u8 *)((u8 *)arg0 + 0x277)) = 0;
    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000 | 0xB010);
    *temp_r9 &= 0xFFFFFFFD;
    fn_800DDA94(arg0, lbl_8022628C, 1);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF7FFF);
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
    (*(f32 *)((u8 *)arg0 + 0xA8)) = (f32) 0.0f;
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
