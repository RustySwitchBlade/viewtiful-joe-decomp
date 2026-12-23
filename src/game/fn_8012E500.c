#include "game.h"

s32 fn_8018B66C(s32);
void fn_8019CF9C(s32);
extern u8 lbl_8023C13C[];

void fn_8012E500(void *arg0) {
    if (((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x100)) < 0) || (fn_8018B66C((s8) (*(u8 *)((u8 *)lbl_803381B0 + 0x160))) != 0)) {
        fn_8019CF9C(arg0);
        return;
    }
    ((void (**)(void *))lbl_8023C13C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
