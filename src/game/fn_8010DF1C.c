#include "game.h"

void fn_800FD6DC(s32);
extern u8 lbl_80226908[];
extern u8 lbl_80226998[];

void fn_8010DF1C(void *arg0) {
    ((void (**)(void *))lbl_80226908)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    ((void (**)(void *))lbl_80226998)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
    fn_800FD6DC(arg0);
}
