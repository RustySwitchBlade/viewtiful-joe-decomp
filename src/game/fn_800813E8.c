#include "game.h"

s16 fn_80005378(s32, s32, f32);
void fn_800A3E34(s32, s32, s32, s32, s32, s32);
void fn_800DDA94(s32, s32, s32);
extern f32 lbl_801FD2D8[];
extern u8 lbl_8021AD3C[];

void fn_800813E8(void *arg0) {
    u8 temp_r0;

    fn_800A3E34(arg0, 0x7530, 1, 0, 0, 0);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000 | 0x8000);
    fn_800DDA94(arg0, lbl_8021AD3C, 5);
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x95));
    if (((s32) temp_r0 == 0) || ((s32) temp_r0 == 3)) {
        (*(u16 *)((u8 *)arg0 + 0x79A)) = fn_80005378(2, -1, lbl_801FD2D8[0]);
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
