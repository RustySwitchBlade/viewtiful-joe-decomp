#include "game.h"
int fn_80192A6C(void) {
    s32 v = *(s8*)((u8*)lbl_803381B0 + 0x160);
    s32 r = (v == 6);
    if (v == 7) r = 2;
    if (v == 8) r = 3;
    return r;
}
