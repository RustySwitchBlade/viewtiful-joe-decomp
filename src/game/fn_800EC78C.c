#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_800FE8C0(void *, s32, s32);

void fn_800EC78C(u8 *entity)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    if (entity[0x277] < 128.0f) entity[0x277] = entity[0x277] + 10.0f;
    if (entity[0x277] > 128.0f) entity[0x277] = 0x80;
    AT(f32, entity, 0xA4) += step;
    if (AT(f32, entity, 0xA4) >= 12.0f) fn_800FE8C0(entity, 2, 0);
}
