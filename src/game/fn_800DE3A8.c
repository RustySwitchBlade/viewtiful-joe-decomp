#include "game.h"
#include "game_math.h"

typedef f32 Mtx34[3][4];

void PSMTXMultVec(Mtx34, GameVec3 *, GameVec3 *);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);

s32 fn_800DE3A8(GameVec3 *point, Mtx34 m, GameVec3 *local, void *unused, f32 *radius, GameVec3 *out)
{
    GameVec3 center;
    GameVec3 d;
    u32 dist;

    PSMTXMultVec(m, local, &center);
    PSVECSubtract(point, &center, &d);
    dist = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist > *radius * *radius) {
        return 0;
    }
    fn_800EA3D0(&d, &d);
    out->x = d.x * *radius + center.x;
    out->y = d.y * *radius + center.y;
    out->z = d.z * *radius + center.z;
    return 1;
}
