#include "game.h"

void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern u8 lbl_8021BB90[];

void fn_80089C38(void *arg0) {
    ((void (**)(void *))lbl_8021BB90)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
