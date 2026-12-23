#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_80241D2C[];

void fn_80156D44(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x120)) & 0x2000;
    if (temp_r9 != 0) {
        fn_8019CF9C(arg0);
        return;
    }
    ((void (**)(void *))lbl_80241D2C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
