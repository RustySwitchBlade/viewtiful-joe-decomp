#include "game.h"

void fn_800DDA94();
extern f32 lbl_801FEDF0[];

void fn_800A3E60(void *arg0) {
    if (!((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x10) && ((u8) (*(u8 *)((u8 *)arg0 + 0x90)) <= 1U) && ((*(f32 *)((u8 *)arg0 + 0x103C)) <= lbl_801FEDF0[0])) {
        fn_800DDA94();
    }
}
