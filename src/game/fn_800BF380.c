#include "game.h"

void fn_800A0740(s32, s32);
void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_80200488[];
extern u8 lbl_8021F3E4[];
extern f32 lbl_8021F41C[];

void fn_800BF380(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x900000);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    fn_800DD9A0(arg0, lbl_8021F3E4);
    fn_800DD9A0(arg0, lbl_8021F41C);
    fn_800A0740(arg0, 0x3E8);
    (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) 1.5707964f;
    (*(f32 *)((u8 *)arg0 + 0x74)) = (f32) 1.5707964f;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x78)) * 0.6f);
        (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x7C)) * 0.6f);
        (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x80)) * 0.6f);
        (*(s32 *)((u8 *)arg0 + 0x5E4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x5E4)) | 0x80);
    } else {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000);
    }
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
    fn_800FE8C0(arg0, 1, 0);
}
