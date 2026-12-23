#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct HitSpec {
    s32 x0;
    Vec3 position;
    u8 pad10[0x1C - 0x10];
    f32 radius;
    u8 pad20[0x28 - 0x20];
    s32 x28;
} HitSpec;

extern HitSpec lbl_80225B94;
void *fn_8019D610(void *, s32);
void PSMTXMultVec(void *, Vec3 *, Vec3 *);
void fn_800DD9A0(void *, void *);

void fn_800F3A7C(void *entity)
{
    Vec3 v;
    u8 *object = fn_8019D610(AT(void *, entity, 0x84), 0);
    f32 scale = 15.0f;
    lbl_80225B94.radius = AT(f32, entity, 0x78) * scale;
    lbl_80225B94.x28 = 1;
    v.x = AT(f32, object, 0x60);
    v.y = AT(f32, object, 0x64);
    v.z = AT(f32, object, 0x68) - (AT(f32, entity, 0x80) - 1.0f) * scale;
    PSMTXMultVec(object, &v, &lbl_80225B94.position);
    fn_800DD9A0(entity, &lbl_80225B94);
}
