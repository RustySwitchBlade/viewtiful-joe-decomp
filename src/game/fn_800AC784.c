#include "game.h"

void fn_800A0740(s32, s32);
void fn_800DD9A0(s32, s32);
void fn_800FE808(s32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern u8 lbl_8021E2B4[];

void fn_800AC784(void *arg0) {
    f32 temp_f31;

    temp_f31 = lbl_803381B0->value52484;
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF7FFF) | 0x10100000 | 0x10);
    fn_800A0740(arg0, 0x3E8);
    fn_800DD9A0(arg0, lbl_8021E2B4);
    fn_801A8D30(arg0, 1.0f);
    fn_800FE808(arg0, (*(f32 *)((u8 *)arg0 + 0x7F0)) * temp_f31, (*(f32 *)((u8 *)arg0 + 0x70)));
    (*(f32 *)((u8 *)arg0 + 0x7F0)) = (f32) 56.0f;
    fn_800FE8C0(arg0, 1, 1);
}
