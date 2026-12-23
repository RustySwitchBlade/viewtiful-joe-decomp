#include "game.h"

extern u8 lbl_8021F008[];

void fn_800BBE04(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x100)) = (f32) lbl_803381B0->value52478;
    ((void (**)(void *))lbl_8021F008)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
