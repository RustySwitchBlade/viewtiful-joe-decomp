#include "game.h"

void fn_8018A220(s32, s32, s32, f32, f32, f32);
extern f32 lbl_80209E24[];
extern f32 lbl_80209E28[];
extern f32 lbl_80209E2C[];

void fn_8015D5A8(void) {
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        fn_8018A220(3, 3, 1, lbl_80209E24[0], lbl_80209E28[0], lbl_80209E2C[0]);
    }
}
