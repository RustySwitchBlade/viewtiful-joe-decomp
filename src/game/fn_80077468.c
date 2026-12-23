#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern f32 lbl_801FCA54[];
extern f32 lbl_801FCA58[];
extern f32 lbl_801FCA5C[];
extern u8 lbl_8021A288[];

void fn_80077468(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) lbl_801FCA54[0];
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF68FF) | 0x100000 | 0x10);
    fn_800DD9A0(arg0, lbl_8021A288);
    fn_801A8D30(arg0, lbl_801FCA58[0]);
    (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) lbl_801FCA5C[0];
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x3E8;
    fn_800FE8C0(arg0, 1, 0);
}
