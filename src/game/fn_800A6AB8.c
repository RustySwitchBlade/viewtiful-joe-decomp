#include "game.h"
extern void (*lbl_8021DB64[])(void* e);
void fn_800A6AB8(void* e) {
    *(u32*)((u8*)e + 0x8C) |= 0x3000;
    lbl_8021DB64[*(u8*)((u8*)e + 0x91)](e);
}
