#include "game.h"

void fn_8019C5C0(s32);
void fn_801A8DA8(s32);
extern u8 lbl_8021F21C[];

void fn_800BEC4C(void *arg0) {
    ((void (**)(void *))lbl_8021F21C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_801A8DA8(arg0);
        fn_8019C5C0(arg0);
    }
}
