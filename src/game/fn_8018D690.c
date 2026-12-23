#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

u8 *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);

void fn_8018D690(u8 *obj, s32 a, s32 b, V3 *pos, V3 *from, V3 *to, s16 s, s16 t, f32 speed)
{
    u8 *child = fn_8009F3C4(a, 0x6B007, b, 0, 0xFF, 0.0f, pos->x, pos->y, pos->z, 0x202, AT(u8, obj, 0x831), AT(u8, obj, 0x794));
    if (child) {
        AT(V3, child, 0x7AC) = *from;
        AT(V3, child, 0x7B8) = *to;
        AT(f32, child, 0xA4) = speed;
        AT(s16, child, 0x9C) = s;
        AT(s16, child, 0x9E) = t;
        AT(f32, child, 0x7EC) = 15.0f;
    }
}
