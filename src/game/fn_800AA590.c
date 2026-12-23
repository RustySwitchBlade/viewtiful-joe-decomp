#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u8 *fn_800C513C(s32, s32, void *);
f32 fn_80032E28(void *);

u8 *fn_800AA590(u8 *owner, s32 kind)
{
    u8 *effect = fn_800C513C(kind, 0, owner + 0x19C);
    if (effect != 0) {
        AT(u32, effect, 0xD0) |= 0x4000;
        AT(u32, effect, 0xD0) &= ~0x2000;
        AT(f32, effect, 0x98) = 0.5f;
        AT(u32, effect, 0x10C) = 0x01040100;
        AT(f32, effect, 0xB4) = 255.0f;
        AT(f32, effect, 0xC4) = 0.699999988079071f;
        AT(f32, effect, 0x40) += 0.0f;
        AT(f32, effect, 0x44) += 64.0f;
        AT(f32, effect, 0x48) += 0.0f;
        if (fn_80032E28(owner) > 1.5707963705062866f) AT(u32, effect, 0xD0) |= 4;
    }
    return effect;
}
