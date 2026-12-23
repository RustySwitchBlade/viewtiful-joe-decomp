#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8019C5C0(void *);

void fn_800B8E1C(u8 *effect)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    AT(f32, effect, 0x7C) += step * 0.6000000238418579f;
    if (AT(f32, effect, 0x7C) >= 1.7000000476837158f) AT(f32, effect, 0x7C) = 1.0f;
    effect[0x277] = effect[0x277] - step * 8.0f;
    if (effect[0x277] < 8.0f) fn_8019C5C0(effect);
}
