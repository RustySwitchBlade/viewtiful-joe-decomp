#include "game.h"

void fn_8019D208(s32);
void memset();

void fn_8019D47C(void *arg0) {
    memset(arg0, 0, 0x7C8);
    (*(u8 *)((u8 *)arg0 + 0x97)) = 5;
    (*(s32 *)((u8 *)arg0 + 0x10C)) = (s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x9C));
    (*(s32 *)((u8 *)arg0 + 0x110)) = 0x200;
    fn_8019D208(arg0);
    (*(s32 *)((u8 *)arg0 + 0x8C)) = 7;
}
