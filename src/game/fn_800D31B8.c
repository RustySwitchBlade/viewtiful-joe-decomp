#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

void PSVECSubtract(Vec3 *, Vec3 *, Vec3 *);
f32 PSVECDotProduct(Vec3 *, Vec3 *);

s32 fn_800D31B8(Vec3 *position, s32 mode)
{
    Vec3 offset;
    f32 depth;
    s32 level;
    PSVECSubtract(position, (Vec3 *)((u8 *)lbl_803381B0 + 0x19E8), &offset);
    depth = PSVECDotProduct((Vec3 *)((u8 *)lbl_803381B0 + 0x1B74), &offset);
    if (mode == 1 && depth <= 1.0f) depth = 1.100000023841858f;
    if (depth > 1.0f) {
        level = (u16)(depth * 0.10000000149011612f);
        if (level > 0x400) level = 0x3FF;
        return level + 0x16;
    }
    return -1;
}
