#include "game.h"

void DCStoreRange(void *, u32);
extern void *lbl_80338100;

void fn_80007FE8(void) {
    u8 *p = *(u8 **)((u8 *)lbl_80338100 + 0x60);
    u8 bits = (p[0x2E] | 2) & ~5;

    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x30) = 0x40;
    *(u16 *)(p + 0x34) = (*(u16 *)(p + 0x34) & ~3) | 2;
    *(s16 *)(p + 0x36) = (*(s16 *)(p + 0x36) | 3) & ~0xC;
    p[0x2E] = bits;
    DCStoreRange(p, 0x6C);
}
