#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

void fn_800F5528(u8 *entity, u8 mode, f32 value)
{
    u8 *a = AT(u8 *, entity, 0x808);
    u8 *b = AT(u8 *, entity, 0x80C);
    u8 *c = AT(u8 *, entity, 0x810);
    AT(s16, entity, 0x9C) = value;
    AT(Vec3, entity, 0x7AC) = AT(Vec3, entity, 0x184);
    if (a != 0) AT(Vec3, a, 0x7AC) = AT(Vec3, a, 0x184);
    if (b != 0) AT(Vec3, b, 0x7AC) = AT(Vec3, b, 0x184);
    if (c != 0) AT(Vec3, c, 0x7AC) = AT(Vec3, c, 0x184);
    entity[0x91] = mode;
}
