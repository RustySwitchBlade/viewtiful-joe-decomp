#include "game.h"

void fn_8018A220(s32, s32, s32, f32, f32, f32);
extern f32 lbl_80209CF8[];
extern f32 lbl_80209CFC[];
extern f32 lbl_80209D00[];

void fn_8015C5B8(void) {
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        fn_8018A220(3, 2, 1, lbl_80209CF8[0], lbl_80209CFC[0], lbl_80209D00[0]);
    }
}
