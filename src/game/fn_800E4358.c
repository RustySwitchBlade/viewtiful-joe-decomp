#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

void PSMTXIdentity(Mtx34);
void fn_800F89C4(Mtx34, Vec3);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);

void fn_800E4358(u8 *entity)
{
    Mtx34 m;
    Vec3 v;
    u8 *child;
    v.x = 0.0f;
    v.y = AT(f32, entity, 0x70);
    v.z = 0.0f;
    PSMTXIdentity(m);
    fn_800F89C4(m, v);
    child = AT(u8 *, entity, 0x84);
    v.x = AT(f32, child, 0x60);
    v.y = 0.0f;
    v.z = AT(f32, child, 0x68);
    PSMTXMultVec(m, &v, &v);
    AT(f32, entity, 0x60) += v.x;
    AT(f32, entity, 0x68) += v.z;
    AT(f32, AT(u8 *, entity, 0x84), 0x60) = 0.0f;
    AT(f32, AT(u8 *, entity, 0x84), 0x68) = 0.0f;
}
