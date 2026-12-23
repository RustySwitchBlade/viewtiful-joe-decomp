#include "game.h"

s32 fn_800E442C(GameVec3 *out, void *curve, s32 x, s32 y, s32 z);

s32 fn_800E490C(GameVec3 *out, void *first, void *second, s32 x, s32 y, s32 z, s32 weight)
{
    GameVec3 a;
    GameVec3 b;
    f32 t;

    if (fn_800E442C(&a, first, x, y, z) == 0) {
        return 0;
    }
    t = (255 - weight) / 255.0f;
    if (weight != 0 && second != NULL) {
        if (fn_800E442C(&b, second, x, y, z) == 0) {
            return 0;
        }
        out->x = t * a.x + (1.0f - t) * b.x;
        out->y = t * a.y + (1.0f - t) * b.y;
        out->z = t * a.z + (1.0f - t) * b.z;
    } else {
        *out = a;
    }
    return 1;
}
