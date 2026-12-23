#include "game.h"

s32 fn_80005378(s32, s32, f32);
void fn_800A3F44(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FE9F8[];

void fn_8009D464(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 0) {
        fn_800A3F44(arg0, 1);
        fn_80005378(2, 3, lbl_801FE9F8[0]);
        fn_800FE8C0(arg0, 1, 0);
    }
}
