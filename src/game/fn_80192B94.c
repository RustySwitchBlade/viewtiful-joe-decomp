#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

/* Maps the upper half of Game's word 0xC8C to one of three numbers, or to 0. */
s32 fn_80192B94(void)
{
    s32 stage = AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000;

    if (stage == 0x06000000) return 0xC2;
    if (stage == 0x06030000) return 0xC2;
    if (stage == 0x02010000) return 0xC3;
    if (stage == 0x03000000) return 10;
    if (stage == 0x03010000) return 10;
    if (stage == 0x03030000) return 10;
    if (stage == 0x03040000) return 10;
    return 0;
}
