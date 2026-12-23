#include "game.h"

s32 fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FDA1C[];
extern u8 lbl_8021BA6C[];

void fn_8008870C(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) lbl_801FDA1C[0];
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF68FF) | 0x100000 | 0x10);
    fn_800DD9A0(arg0, lbl_8021BA6C);
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x1388;
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0;
    fn_800FE8C0(arg0, 1, (*(u8 *)((u8 *)arg0 + 0x95)));
}
