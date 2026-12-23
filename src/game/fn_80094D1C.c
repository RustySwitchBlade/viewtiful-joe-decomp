#include "game.h"

void fn_800FE8C0(void *, s32, s32);

void fn_80094D1C(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800FE8C0(arg0, 1, 0);
}
