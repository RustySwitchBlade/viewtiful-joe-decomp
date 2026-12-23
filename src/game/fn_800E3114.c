#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u32 fn_800E3114(void)
{
    void *node = AT(void *, lbl_803381B0, 0x4E180);
    if (node != 0) {
        while (AT(void *, node, 0x10) != 0) node = AT(void *, node, 0x10);
        return (AT(u32, node, 0xC) + AT(u32, node, 0x0) + 31) & ~31;
    }
    return (AT(u32, lbl_803381B0, 0x580) + 31) & ~31;
}
