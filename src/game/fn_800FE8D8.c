#include "game.h"

void fn_800FE8D8(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4) {
    (*(u8 *)((u8 *)arg0 + 0x90)) = arg1;
    (*(u8 *)((u8 *)arg0 + 0x91)) = arg2;
    (*(u8 *)((u8 *)arg0 + 0x92)) = arg3;
    (*(u8 *)((u8 *)arg0 + 0x93)) = arg4;
}
