#include "game.h"

void fn_8019BF80(s32 arg0) {
    if ((lbl_803381B4 & 0x04000000) && ((s32) lbl_803381B0->flagsA80 >= 0)) {
        (*(s32 *)((u8 *)lbl_803381B0 + 0x5242C)) = arg0;
    }
}
