#include "game.h"

extern f32 lbl_802033A4[];
extern f32 lbl_802033A8[];
extern s32 lbl_8026E954[];

void fn_80105DDC(void *arg0) {
    f32 var_f0;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 3) {
        if (lbl_8026E954[0] & 0x10001) {
            var_f0 = lbl_802033A4[0];
            goto block_5;
        }
        if (lbl_8026E954[0] & 0x20002) {
            var_f0 = lbl_802033A8[0];
block_5:
            (*(f32 *)((u8 *)arg0 + 0x2EC)) = var_f0;
        }
        if (!(lbl_8026E954[0] & 0x800)) {
            (*(u8 *)((u8 *)arg0 + 0x92)) = 4U;
        }
    }
}
