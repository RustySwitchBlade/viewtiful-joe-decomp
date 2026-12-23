#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))
#define BIT_SET(bits, n) (*(u32 *)((u8 *)(bits) + (((n) >> 5) << 2)) |= 0x80000000 >> ((n) & 31))
#define BIT_CLEAR(bits, n) (*(u32 *)((u8 *)(bits) + (((n) >> 5) << 2)) &= ~(0x80000000 >> ((n) & 31)))

void fn_800EE084(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    u32 *bits;
    s16 i;

    switch (entity->state92) {
    case 0:
        entity->valueA4 -= dt;
        if (entity->valueA4 < 0.0f) {
            u32 *flags = (u32 *)((u8 *)entity + 0x17C);
            BIT_SET(flags, entity->index9C + 1);
            BIT_CLEAR(flags, entity->index9C + 5);
            entity->valueA4 = 60.0f;
            if (++entity->index9C > 3) {
                AT(u32, entity, 0x804) |= 0x40000000;
                entity->state92++;
                entity->valueA4 *= 0.5f;
            }
        }
        break;
    case 1:
        for (i = 0; i <= 3; i++) {
            bits = (u32 *)((u8 *)entity + 0x17C);
            BIT_SET(bits, i + 1);
            BIT_CLEAR(bits, i + 5);
        }
        entity->valueA4 -= dt;
        if (entity->valueA4 < 0.0f) {
            entity->valueA4 = 15.0f;
            if (AT(u32, entity, 0x17C) & 0x80000) {
                AT(u32, entity, 0x17C) = (AT(u32, entity, 0x17C) & ~0x80000) | 0x40000;
            } else {
                AT(u32, entity, 0x17C) = (AT(u32, entity, 0x17C) | 0x80000) & ~0x40000;
            }
        }
        break;
    }
}
