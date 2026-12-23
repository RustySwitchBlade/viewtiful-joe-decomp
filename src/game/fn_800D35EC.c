#include "game.h"

extern u8 lbl_8022122C[];

void fn_800D35EC(void *arg0) {
    if (!(lbl_803381B0->flagsA70 & 0x4000)) {
        ((void (**)(void *))lbl_8022122C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    }
}
