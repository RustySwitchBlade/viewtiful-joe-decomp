#include "game.h"

extern u8 lbl_8022549C[];

void fn_800EAD94(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x100)) = (f32) lbl_803381B0->value52478;
    ((void (**)(void *))lbl_8022549C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
