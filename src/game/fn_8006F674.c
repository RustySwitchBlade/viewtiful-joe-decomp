#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

void fn_800F89C4(Mtx34, Vec3);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);

Vec3 fn_8006F674(u8 *entity, Vec3 *offsetIn, Vec3 *rotationIn)
{
    Vec3 offset = *offsetIn;
    Vec3 rotation = *rotationIn;
    Mtx34 m;
    fn_800F89C4(m, rotation);
    PSMTXMultVec(m, &offset, &rotation);
    AT(f32, entity, 0x60) += rotation.x;
    AT(f32, entity, 0x64) += rotation.y;
    AT(f32, entity, 0x68) += rotation.z;
    return rotation;
}
