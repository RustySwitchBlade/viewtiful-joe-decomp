#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern u8 lbl_80218BA8[];

void fn_8006AA38(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x100;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x100000);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0xFA0;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = temp_r9;
    fn_800DD9A0(arg0, lbl_80218BA8);
    fn_801A8D30(arg0, 1.0f);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        fn_800FE8C0(arg0, 1, 0);
        return;
    }
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
    fn_800FE8C0(arg0, 1, 1);
}
