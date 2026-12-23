#include "game.h"

typedef f32 Mtx34[3][4];
typedef struct Vec3 { f32 x, y, z; } Vec3;

void fn_800F8B00(void *, void *, s32, void *, s32, s32);
u32 PSMTXInverse(Mtx34, Mtx34);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);

s32 fn_800DE5C4(Vec3 *point, void *a, s32 b, void *c, Vec3 *extent)
{
    Vec3 local;
    Mtx34 inverse;
    Mtx34 m;
    fn_800F8B00(m, a, b, c, 0, 0);
    PSMTXInverse(m, inverse);
    PSMTXMultVec(inverse, point, &local);
    if (__builtin_fabsf(local.x) > extent->x || __builtin_fabsf(local.y) > extent->y
        || __builtin_fabsf(local.z) > extent->z) {
        return 0;
    }
    return 1;
}
