#include "game.h"

s32 fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
extern f32 lbl_8020474C[];
extern f32 lbl_80204750[];
extern f32 lbl_80204754[];
extern f32 lbl_80204758[];

void fn_80116BB0(void) {
    fn_800F47C8(-1, 0x40007, 0x80, 1, 0xFF, 0x202, 0, lbl_8020474C[0], lbl_80204750[0], lbl_80204754[0], lbl_80204758[0]);
    fn_8012A0E4(0, 0);
}
