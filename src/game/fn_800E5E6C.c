#include "game.h"

void fn_800E7120(s32);
void fn_8019C444(s32);
extern u8 lbl_80223B04[];

void fn_800E5E6C(void *arg0) {
    ((void (**)(void *))lbl_80223B04)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019C444(arg0);
        return;
    }
    fn_800E7120(arg0);
}
