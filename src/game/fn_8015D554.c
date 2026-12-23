#include "game.h"

void fn_8018A220(s32, s32, s32, f32, f32, f32);
extern f32 lbl_80209E18[];
extern f32 lbl_80209E1C[];
extern f32 lbl_80209E20[];

void fn_8015D554(void) {
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        fn_8018A220(3, 0, 1, lbl_80209E18[0], lbl_80209E1C[0], lbl_80209E20[0]);
    }
}
