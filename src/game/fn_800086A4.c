#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u32 lbl_803381B4;
extern void *lbl_80338100;
s32 CARDUnmount(s32);

s32 fn_800086A4(void)
{
    u32 *flags;
    CARDUnmount(0);
    CARDUnmount(1);
    flags = &lbl_803381B4;
    *flags |= 0x2000;
    AT(u32, lbl_80338100, 0x34) = 0;
    return 1;
}
