#include "game.h"

void fn_800EE310(void *arg0) {
    s32 *temp_r9;
    s32 *temp_r9_2;

    if (lbl_803381B0->flagsA70 & 0x08000000) {
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
        *temp_r9 &= 0xFBFFFFFF;
        return;
    }
    temp_r9_2 = (*(s32 *)((u8 *)arg0 + 0x304));
    *temp_r9_2 |= 0x04000000;
}
