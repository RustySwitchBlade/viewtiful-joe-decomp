#include "game.h"

extern s32 lbl_802C7234[];

void fn_8009E528(s32 arg0) {
    lbl_803381B0->flagsA8C |= 0x2000;
    lbl_802C7234[0] = arg0;
}
