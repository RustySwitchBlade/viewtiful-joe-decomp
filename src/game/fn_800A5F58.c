#include "game.h"
extern void (*lbl_8021D9D8[])(void* e);
void fn_800A5F58(void* e) {
    *(u32*)((u8*)e + 0x8C) |= 0x1000;
    lbl_8021D9D8[*(u8*)((u8*)e + 0x91)](e);
}
