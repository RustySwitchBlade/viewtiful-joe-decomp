#include "game.h"

f32 fn_800EA358();
void fn_800F6964(f32);
extern f32 lbl_80202BD0[];

u8 fn_800F6B10(void *arg0) {
    fn_800F6964((*(f32 *)((u8 *)arg0 + 0x74)));
    return (u8) (s32) (fn_800EA358() / lbl_80202BD0[0]);
}
