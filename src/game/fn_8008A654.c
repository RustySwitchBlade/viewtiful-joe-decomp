#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

void fn_800A3E34(u8 *, s32, s32, s32, s32, s32);
void *fn_800F47C8(s32 a, u32 type, s32 b, s32 c, s32 d, f32 rot, f32 x, f32 y, f32 z, s32 e, s32 f);

void fn_8008A654(u8 *obj)
{
    fn_800A3E34(obj, 30000, 1, 0, 0, 0);
    AT(u32, obj, 0x8C) &= ~0x700;
    AT(u32, obj, 0x8C) &= ~0x3000;
    AT(u32, obj, 0x8C) |= 0x10110000;
    AT(void *, obj, 0x1060) = fn_800F47C8(-1, 0x40007, 0xDB, 0, 0xFF, -1.5707964f, AT(f32, obj, 0x184) - 135.0f, 0.0f, AT(f32, obj, 0x18C), 0x202, 0);
    AT(void *, obj, 0x1064) = fn_800F47C8(-1, 0x40007, 0x1A, 0, 0xFF, 0.0f, 0.0f, 0.0f, AT(f32, obj, 0x18C), 0x202, 0);
    AT(V3, obj, 0x7AC) = AT(V3, obj, 0x60);
    AT(u8, obj, 0x90)++;
}
