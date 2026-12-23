#include "game.h"

extern u8 lbl_802DDEB4[];

void fn_801269BC(s32 index, void *src) {
    u8 *entry = lbl_802DDEB4 + index * 0x20;
    volatile u32 *p = (volatile u32 *)((u8 *)src + 4);
    *(u32 *)(entry + 0) = *(u32 *)((u8 *)src + 0);
    *(u32 *)(entry + 8) = (u32)src + *(u32 *)((u8 *)src + 4);
    *(u32 *)(entry + 4) = (u32)src + *++p;
    *(u32 *)(entry + 12) = (u32)src + p[1];
}
