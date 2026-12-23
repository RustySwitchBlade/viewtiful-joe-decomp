#include "game.h"

void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_8019CBF4(s32);
extern u8 lbl_8021F5E8[];

void fn_800C1A14(void *arg0) {
    void *temp_r30;

    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x78C));
    ((void (**)(void *))lbl_8021F5E8)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_8019CBF4((*(s32 *)((u8 *)temp_r30 + 0x0)));
        fn_8019CBF4((*(s32 *)((u8 *)temp_r30 + 0x4)));
        fn_800A402C(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
