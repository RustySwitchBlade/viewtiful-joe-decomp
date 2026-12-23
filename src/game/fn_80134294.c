#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_8023D64C[];

void fn_80134294(void *arg0) {
    if ((s8) (*(u8 *)((u8 *)lbl_803381B0 + 0xAF4)) > 0) {
        fn_8019CF9C(arg0);
        return;
    }
    ((void (**)(void *))lbl_8023D64C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
