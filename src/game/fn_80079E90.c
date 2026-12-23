#include "game.h"

void fn_800A0740(s32, s32);
void fn_800DD9A0(s32, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern u8 lbl_8021A5E0[];
extern u8 lbl_8021A618[];

void fn_80079E90(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x910000);
    fn_800DD9A0(arg0, lbl_8021A5E0);
    fn_800DD9A0(arg0, lbl_8021A618);
    fn_800A0740(arg0, 0x3E8);
    (*(u16 *)((u8 *)arg0 + 0x832)) = 0x28;
    fn_801A8D30(arg0, 0.8f);
    fn_800E348C(arg0, 0, 0, 1, 0);
    fn_800FE8C0(arg0, 1, 0);
}
