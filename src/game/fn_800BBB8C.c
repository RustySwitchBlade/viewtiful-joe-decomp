#include "game.h"

void fn_800A3F44(void *, s32);
void fn_800FE8C0(void *, s32, s32);

void fn_800BBB8C(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800A3F44(arg0, 1);
    fn_800FE8C0(arg0, 1, 0);
}
