#include "game.h"

void fn_80075CB8(s32);
extern u8 lbl_8021A11C[];

void fn_80075C6C(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x39) {
        ((void (**)(void *))lbl_8021A11C)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
        return;
    }
    fn_80075CB8(arg0);
}
