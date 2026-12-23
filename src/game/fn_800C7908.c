#include "game.h"

void fn_8019CAC0();
extern u8 lbl_80221080[];

void fn_800C7908(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0xD0)) & 1;
    if (temp_r9 != 0) {
        fn_8019CAC0();
        return;
    }
    ((void (**)(void *))lbl_80221080)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
}
