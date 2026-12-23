#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_80240B54[];

void fn_8014E874(void *arg0) {
    ((void (**)(void *))lbl_80240B54)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x11C)) & 0x4000) {
        fn_8019CF9C(arg0);
    }
}
