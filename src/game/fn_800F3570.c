#include "game.h"

void fn_800DD4C4(s32);
extern u8 lbl_80225B88[];

void fn_800F3570(void *arg0) {
    ((void (**)(void *))lbl_80225B88)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    fn_800DD4C4(arg0);
}
