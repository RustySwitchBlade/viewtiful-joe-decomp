#include "game.h"
#include "game_math.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8019CAC0(u8 *);
u8 *fn_800C503C(int, int, int, int);

void fn_800AA1F0(u8 *obj, u32 flags, s32 type, s32 a, s32 b, s32 c)
{
    GameVec3 saved;
    u8 *n;
    s32 kind = type & 0x7FFFFFFF;
    u8 *old = AT(u8 *, obj, 0xFE0);

    if (old) {
        saved = AT(GameVec3, old, 0x40);
        fn_8019CAC0(old);
        AT(u8 *, obj, 0xFE0) = 0;
    }
    n = fn_800C503C(kind, a, b, c);
    if (n) {
        AT(u32, n, 0xD0) |= 0x4000;
        AT(f32, n, 0x98) = 0.5f;
        AT(s16, n, 0xD4) = 1;
        AT(f32, n, 0x238) = 20.0f;
        AT(u32, n, 0x10C) = 0;
        AT(u8 *, obj, 0xFE0) = n;
        AT(u8, n, 0x10B) = 0;
        if (flags & 2) {
            AT(GameVec3, n, 0x40) = saved;
            if (type < 0) {
                AT(u32, n, 0xD0) |= 4;
            }
        }
    }
}
