#include "game.h"

extern u8 lbl_8022762C[];

void fn_80110620(void *arg0) {
    ((void (**)(void *))lbl_8022762C)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    lbl_803381B0->flagsA70 |= 0x08000000;
}
