#include "game.h"

void fn_800FE8C0(void *, s32, s32);

void fn_80079C40(void *arg0) {
    fn_800FE8C0(arg0, 0, 0);
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x2710;
}
