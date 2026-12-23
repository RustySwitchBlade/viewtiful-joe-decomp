#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u32 lbl_803381B4;
void fn_8000BE1C(s32);
void fn_80117F20(void);

void fn_800E13E0(void)
{
    void *game = lbl_803381B0;
    if (AT(u32, game, 0xA48) == 0) {
        if (AT(u8, game, 0xC8C) == 8 && AT(u8, game, 0x158) == 8 && AT(u8, game, 0xC8D) != AT(u8, game, 0x159)) {
            u32 *flags = &lbl_803381B4;
            *flags |= 0x400000;
        }
        fn_8000BE1C(4);
        {
            void *now = lbl_803381B0;
            u32 low = AT(u32, now, 0x580);
            u32 high = AT(u32, now, 0x584);
            AT(u32, now, 0xA48) = low;
            AT(u32, now, 0xA4C) = high;
        }
        fn_80117F20();
    }
}
