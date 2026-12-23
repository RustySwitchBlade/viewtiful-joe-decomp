#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_8023E6E8[];

void fn_8014143C(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x118)) & 0x1000;
    if (temp_r9 != 0) {
        fn_8019CF9C(arg0);
        return;
    }
    ((void (**)(void *))lbl_8023E6E8)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
