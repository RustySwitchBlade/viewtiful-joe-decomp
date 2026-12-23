#include "game.h"
int fn_800A9BA0(void* target) {
    u8* p = *(u8**)((u8*)lbl_803381B0 + 0xC78);
    int n = 0;
    if (!p) return 0;
    do {
        if (p != target && *(u8*)(p + 0x94) == 0xA4 && (*(u32*)(p + 0x8C) & 1) && (*(s16*)(p + 0x9B6) & 2)) n++;
        p = *(u8**)(p + 0x784);
    } while (p);
    return n;
}
