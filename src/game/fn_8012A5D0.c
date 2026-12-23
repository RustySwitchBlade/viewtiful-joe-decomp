#include "game.h"

extern f32 lbl_80206540[];

void fn_8012A5D0(f32 farg0) {
    s32 var_r8;

    var_r8 = 0x14;
    if ((s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC8C)) & 0xFFFF0000) == 0x05050000) {
        var_r8 = 0;
    }
    (*(s32 *)((u8 *)lbl_803381B0 + 0x52504)) = (s32) ((s32) (farg0 * lbl_80206540[0]) - var_r8);
}
