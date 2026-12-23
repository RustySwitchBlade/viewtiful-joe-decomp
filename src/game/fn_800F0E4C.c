#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

double fn_801B527C(double);
u32 fn_8019D630(void);

void fn_800F0E4C(u8 *effect)
{
    f32 dt = AT(f32, lbl_803381B0, 0x52484);
    f32 swing;

    swing = fn_801B527C(AT(f32, effect, 0xA4) * 3.1415927f / 180.0f) * 3.1415927f / 180.0f;
    AT(f32, effect, 0x6C) += swing * dt;
    AT(f32, effect, 0xA4) += AT(f32, effect, 0xA8) * dt;
    if (AT(f32, effect, 0xA4) >= 360.0f) {
        AT(f32, effect, 0xA4) -= 360.0f;
        AT(f32, effect, 0xA8) = (u8)(fn_8019D630() % 3) + 3.0f;
    }
}
