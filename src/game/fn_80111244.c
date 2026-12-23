#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

void fn_800F89C4(Mtx34, Vec3);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);

void fn_80111244(u8 *entity, f32 distance, f32 angle)
{
    Vec3 offset;
    Vec3 rotation;
    Mtx34 m;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance;
    rotation.x = 0.0f;
    rotation.y = angle;
    rotation.z = 0.0f;
    fn_800F89C4(m, rotation);
    PSMTXMultVec(m, &offset, &rotation);
    AT(f32, entity, 0x184) += rotation.x;
    AT(f32, entity, 0x188) += rotation.y;
    AT(f32, entity, 0x18C) += rotation.z;
}
