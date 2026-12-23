#include "game.h"
extern void (*lbl_8021C9E0[])(void* e);
void fn_8009CDC4(void* e) {
    *(u32*)((u8*)e + 0x8C) |= 0x1000;
    lbl_8021C9E0[*(u8*)((u8*)e + 0x91)](e);
}
