#include "game.h"

void fn_800FE8C0(void *, s32, s32);

void fn_80075118(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = 0;
    fn_800FE8C0(arg0, 0, 0);
}
