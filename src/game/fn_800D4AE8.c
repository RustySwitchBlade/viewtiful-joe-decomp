#include "game.h"

extern u8 lbl_80221238[];

void fn_800D4AE8(void *arg0) {
    if (!(lbl_803381B0->flagsA70 & 0x4000)) {
        ((void (**)(void *))lbl_80221238)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    }
}
