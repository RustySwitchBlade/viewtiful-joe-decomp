#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80111EE0(void *);
void fn_80112758(void);

s32 fn_801126EC(void)
{
    u8 *menu = (u8 *)lbl_803381B0 + 0x36C;
    if (AT(u32, lbl_803381B0, 0xA70) & 0x8000) {
        fn_80111EE0(menu);
        if (AT(u8, menu, 0x91) == 0) return 1;
    }
    fn_80112758();
    return AT(u8, lbl_803381B0, 0xC97) == 1;
}
