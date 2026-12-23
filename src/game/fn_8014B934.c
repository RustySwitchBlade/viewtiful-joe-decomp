#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_8023FD04[];

void fn_8014B934(void *arg0) {
    ((void (**)(void *))lbl_8023FD04)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000) {
        fn_8019CF9C(arg0);
    }
}
