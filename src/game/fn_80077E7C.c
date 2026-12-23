#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern u8 lbl_8021A34C[];

void fn_80077E7C(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF68FF);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    fn_800DD9A0(arg0, lbl_8021A34C);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        fn_801A8D30(arg0, 3.0f);
    }
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x3E8;
    (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) 0.0f;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 1);
    fn_800FE8C0(arg0, 1, 0);
}
