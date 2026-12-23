#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);
u8 *fn_800C5228(s32, s32, Vec3 *, s32);

void fn_800CD934(void *effect)
{
    f32 *v = (f32 *)((u8 *)effect + 0x114);
    u8 step = AT(u8, effect, 0xA5);

    AT(f32, effect, 0x40) = (256.0f - v[0]) / 20.0f * (s32)step + v[0];
    AT(f32, effect, 0x44) = (224.0f - v[1]) / 20.0f * (s32)step;
    AT(f32, effect, 0x44) += v[1];
    if (++AT(u8, effect, 0xA5) > 19) {
        AT(u8, effect, 0xA4)++;
    }
    PSVECAdd((Vec3 *)((u8 *)effect + 0x74), (Vec3 *)((u8 *)effect + 0x80), (Vec3 *)((u8 *)effect + 0x74));
    AT(f32, effect, 0x98) += AT(f32, effect, 0x9C);
    if (AT(f32, effect, 0x98) > 1.0f) {
        AT(f32, effect, 0x98) = 1.1f;
    }
    AT(f32, effect, 0x9C) *= AT(f32, effect, 0xA0);
}

void fn_800CDA40(void *effect)
{
    Vec3 position;
    u8 *spark;

    position.x = 256.0f;
    position.y = 224.0f;
    position.z = 0.0f;
    spark = fn_800C5228(0x76, 1, &position, 2);
    if (spark) {
        AT(f32, spark, 0xC4) = 0.9f;
        AT(u32, spark, 0x10C) = 0x01040100;
        AT(f32, spark, 0x98) = 1.3f;
    }
    AT(f32, effect, 0x40) = 256.0f;
    AT(f32, effect, 0x44) = 224.0f;
    AT(f32, effect, 0xA8) = 255.0f;
    AT(f32, effect, 0xAC) = 255.0f;
    AT(f32, effect, 0xB0) = 255.0f;
    AT(f32, effect, 0x7C) = 0.0f;
    AT(f32, effect, 0x98) += AT(f32, effect, 0x9C);
    if (AT(f32, effect, 0x98) > 1.0f) {
        AT(f32, effect, 0x98) = 1.1f;
    }
    AT(u8, effect, 0xA5) = 0;
    AT(u8, effect, 0xA4)++;
    AT(f32, effect, 0x88) = 70.3125f;
}
