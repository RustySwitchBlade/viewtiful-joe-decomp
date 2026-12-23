#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u8 *fn_800F47C8(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, int f, u8 group);

void fn_80116008(void)
{
    u8 *g = (u8 *)lbl_803381B0;
    u8 *object;

    AT(f32, g, 0x524C0) = 53.0f;
    AT(f32, g, 0x524C4) = 0.0f;
    AT(f32, g, 0x524C8) = 13062.0f;
    AT(f32, g, 0x524CC) = 4853.0f;
    AT(f32, g, 0x524D0) = 0.0f;
    AT(f32, g, 0x524D4) = 0.0f;
    object = fn_800F47C8(-1, 7, 0xD8, 0, 0.0f, 0, 3309.0f, 1200.0f, 5014.0f, 0x202, 0);
    if (object != 0) {
        object[0x798] = 1;
        AT(f32, object, 0x78) = 2.0f;
        AT(f32, object, 0x80) = 2.0f;
    }
    if (!(AT(u32, lbl_803381B0, 0x144) & 0x20000000)) {
        fn_800F47C8(-1, 0x40007, 0x26, 1, 0.0f, 1, -10.0f, 5.0f, 6780.0f, 0x1004202, 0);
    }
    AT(u32, lbl_803381B0, 0xAC0) |= 0x1000;
}
