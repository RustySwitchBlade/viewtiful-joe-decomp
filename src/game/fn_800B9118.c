#include "game.h"

void fn_800A0740(s32, s32);
void fn_800A3118(s32);
void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern f32 lbl_801FFE1C[];
extern f32 lbl_801FFE20[];
extern u8 lbl_8021EB8C[];
extern u8 lbl_8021EBC4[];

void fn_800B9118(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) lbl_801FFE1C[0];
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000);
    fn_800A0740(arg0, 0x1770);
    (*(u16 *)((u8 *)arg0 + 0x832)) = 0x5DC;
    fn_800A3118(arg0);
    (*(u16 *)((u8 *)arg0 + 0x2CA)) = 8;
    fn_800DD9A0(arg0, lbl_8021EB8C);
    fn_800DD9A0(arg0, lbl_8021EBC4);
    fn_801A8D30(arg0, lbl_801FFE20[0]);
    fn_800FE8C0(arg0, 1, 0);
}
