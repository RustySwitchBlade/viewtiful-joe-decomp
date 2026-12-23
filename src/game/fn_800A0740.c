#include "game.h"
int fn_800A0740(void* e, u32 value) {
    s32 v = *(s8*)((u8*)lbl_803381B0 + 0xF1);
    if (v == 2) value += value >> 2;
    if (v == 3) value += value >> 2;
    *(u16*)((u8*)e + 0xFAC) = value;
    *(u16*)((u8*)e + 0xFAE) = value;
    return value;
}
