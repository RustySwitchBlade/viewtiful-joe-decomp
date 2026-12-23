#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_801A8D30(s32, f32);
extern f32 lbl_801FBD84[];
extern u8 lbl_80218EB4[];

void fn_8006C284(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10100000 | 0x50);
    fn_800DD9A0(arg0, lbl_80218EB4);
    fn_801A8D30(arg0, lbl_801FBD84[0]);
    fn_800FE8C0(arg0, 1, 0);
}
