#include "game.h"

extern u8 lbl_80225580[];

void fn_800EC89C(void *arg0) {
    if ((s32) lbl_803381B0->value52430 == 0) {
        ((void (**)(void *))lbl_80225580)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    }
}
