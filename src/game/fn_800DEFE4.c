#include "game.h"

void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32 x);

/*
 * Finds the point nearest to point on the line a..b, stores it in nearest and returns its distance from point. If a and
 * b coincide, nearest is a. Mode 0 returns -1 when the nearest point is outside the segment, mode 2 when it is past b.
 */
f32 fn_800DEFE4(GameVec3 *point, GameVec3 *a, GameVec3 *b, GameVec3 *nearest, s32 mode)
{
    GameVec3 delta;
    f32 t;

    if (fn_800E90A4(b, a) <= 1.1920929e-07f) {
        *nearest = *a;
    } else {
        PSVECSubtract(b, a, &delta);
        t = -(delta.x * (a->x - point->x) + delta.y * (a->y - point->y) + delta.z * (a->z - point->z)) /
            (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (mode == 0 && (t < 0.0f || t > 1.0f)) {
            return -1.0f;
        }
        if (mode == 2 && t > 1.0f) {
            return -1.0f;
        }
        nearest->x = a->x + delta.x * t;
        nearest->y = a->y + delta.y * t;
        nearest->z = a->z + delta.z * t;
    }
    return sqrtf(fn_800E90A4(nearest, point));
}
