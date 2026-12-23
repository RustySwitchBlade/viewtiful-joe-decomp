#include "game.h"

void fn_8018A220(s32, s32, s32, f32, f32, f32);
extern f32 lbl_80209CEC[];
extern f32 lbl_80209CF0[];
extern f32 lbl_80209CF4[];

void fn_8015C558(void) {
    if (!(lbl_803381B0->flagsA70 & 0x08000000) && ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) < 0)) {
        fn_8018A220(3, 1, 1, lbl_80209CEC[0], lbl_80209CF0[0], lbl_80209CF4[0]);
    }
}
