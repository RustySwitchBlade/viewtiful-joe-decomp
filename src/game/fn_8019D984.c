#include "game.h"
int fn_8019D984(void) {
    u32 f = *(u32*)((u8*)lbl_803381B0 + 0xAA4);
    int r = 0;
    if (f & 0x08000000) r = 1;
    if (f & 0x40000000) r = 2;
    return r;
}
