#include "game.h"

void fn_800FE8C0(void *arg0, s8 arg1, s8 arg2) {
    (*(u8 *)((u8 *)arg0 + 0x92)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x93)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x91)) = arg2;
    (*(u8 *)((u8 *)arg0 + 0x90)) = arg1;
}
