#include "game.h"

extern s32 lbl_8026E954[];

void fn_8010B000(void *arg0) {
    if (((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 3) && !(lbl_8026E954[0] & 0x400)) {
        lbl_803381B0->flagsA8C |= 0x200;
    }
}
