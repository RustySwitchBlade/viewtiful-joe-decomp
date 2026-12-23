#include "game.h"

void fn_8018F640(s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 lbl_80206B0C[];
extern f32 lbl_80206B10[];
extern f32 lbl_80206B14[];

void fn_80132C18(void *arg0) {
    fn_8018F640(arg0, 3, 0, -1, 1, lbl_80206B0C[0], lbl_80206B10[0], lbl_80206B14[0]);
}
