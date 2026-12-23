#include "game.h"

void fn_8019D208(s32);

void fn_8019D3E8(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x97)) = 1;
    (*(s32 *)((u8 *)arg0 + 0x10C)) = (s32) (arg0 + 0xB90);
    (*(s32 *)((u8 *)arg0 + 0x110)) = 0x20;
    fn_8019D208(arg0);
}
