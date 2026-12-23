#include "game.h"
#include "game_math.h"

typedef f32 Mtx34[3][4];

void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);

/* Moves the point onto the side of a cylinder with radius extent->x and half height extent->y, given in the space of
 * m. Returns 0 if the point is outside the cylinder. */
s32 fn_800DE4D4(GameVec3 *point, Mtx34 m, Mtx34 inverse, GameVec3 *extent, GameVec3 *out)
{
    GameVec3 local;

    PSMTXMultVec(inverse, point, &local);
    if (local.x * local.x + local.z * local.z > extent->x * extent->x || __builtin_fabs(local.x) > extent->x
        || __builtin_fabs(local.y) > extent->y) {
        return 0;
    }
    out->x = local.x;
    out->y = 0.0f;
    out->z = local.z;
    fn_800EA3D0(out, out);
    out->x = out->x * extent->x;
    out->y = local.y;
    out->z = out->z * extent->x;
    PSMTXMultVec(m, out, out);
    return 1;
}

/* Constants no code refers to, between this function's pool and fn_800DE66C's; probably the pool of a function the
 * original linker stripped. */
const f32 lbl_8020194C[20] __attribute__((section(".rodata"))) = {
    1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 1024000000.0f, 0.0f,
};
