#include "game.h"

void fn_8019D208(s32);
void memset();

void fn_8019D424(void *arg0) {
    memset(arg0, 0, 0xFA8);
    (*(u8 *)((u8 *)arg0 + 0x97)) = 2;
    (*(s32 *)((u8 *)arg0 + 0x10C)) = (s32) (arg0 + 0xB90);
    (*(s32 *)((u8 *)arg0 + 0x110)) = 0x20;
    fn_8019D208(arg0);
}
