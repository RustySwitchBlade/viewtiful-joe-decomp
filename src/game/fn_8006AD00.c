#include "game.h"

void fn_800FE8D8(void *, s32, s32, s32, s32);

void fn_8006AD00(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800FE8D8(arg0, 1, 2, 1, 0);
}
