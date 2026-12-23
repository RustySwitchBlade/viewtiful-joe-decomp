#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern f32 lbl_801FD764[];
extern f32 lbl_801FD768[];
extern f32 lbl_801FD76C[];
extern u8 lbl_8021B6EC[];

void fn_80086408(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) lbl_801FD764[0];
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x100000);
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0;
    fn_800DD9A0(arg0, lbl_8021B6EC);
    fn_801A8D30(arg0, lbl_801FD768[0]);
    (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) lbl_801FD76C[0];
    fn_800FE8C0(arg0, 1, 1);
}
