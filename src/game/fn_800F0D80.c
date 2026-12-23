#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u8 *fn_800C503C(s32, s32, s32, s32);
s32 fn_8019D630(void);

void fn_800F0D80(u8 *entity)
{
    u8 *effect = fn_800C503C(0x2C7, 4, AT(s32, entity, 0x84), 0);
    u32 r;
    AT(u8 *, entity, 0x7E4) = effect;
    if (effect != 0) {
        AT(f32, effect, 0x98) = 2.5f;
        AT(f32, effect, 0x44) -= 200.0f;
        AT(s16, effect, 0xD4) = -1;
    }
    r = fn_8019D630();
    entity[0x90]++;
    AT(f32, entity, 0xA8) = (u8)(r % 3) + 3;
}
