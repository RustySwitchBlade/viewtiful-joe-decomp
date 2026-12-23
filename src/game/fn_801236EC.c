#include "game.h"
void fn_801236EC(void* a, u8* table) {
    u8 v = *(u8*)((u8*)a + 0x59);
    u8* p = table + 0x319A;
    if (!(p[v] & 1)) return;
    *(u8*)((u8*)a + 0x59) = 9;
    *(u8*)((u8*)a + 0x54) = (*(u8*)((u8*)a + 0x54) & 0xF0) | 9;
}
