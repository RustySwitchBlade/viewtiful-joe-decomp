#include "game.h"
extern void (*lbl_80217ADC[])(void* e);
void fn_800597E4(void* e) {
    u32 f = *(u32*)((u8*)e + 0x17C);
    f |= 0xF8000000;
    f &= ~0x04000000;
    *(u32*)((u8*)e + 0x8C) |= 4;
    *(u32*)((u8*)e + 0x17C) = f;
    lbl_80217ADC[*(u8*)((u8*)e + 0x91)](e);
}
