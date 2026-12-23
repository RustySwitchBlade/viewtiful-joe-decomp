#include "game.h"

void fn_800A3E34(void *, s32, s32, s32, s32, s32);

void fn_8009D400(void *arg0) {
    s32 delay = 100;
    if ((*(u8 *)((u8 *)arg0 + 0x95)) == 2) {
        delay = 20;
    }
    fn_800A3E34(arg0, delay, 1, 0, 0, 0);
    (*(u8 *)((u8 *)arg0 + 0x90))++;
}
