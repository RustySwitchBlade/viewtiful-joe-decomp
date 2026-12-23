#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_80249598[];

void fn_80188B5C(void *arg0) {
    s32 temp_r9;

    temp_r9 = lbl_803381B0->flagsA70 & 0x8000;
    if (temp_r9 != 0) {
        fn_8019CF9C(arg0);
        return;
    }
    ((void (**)(void *))lbl_80249598)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
