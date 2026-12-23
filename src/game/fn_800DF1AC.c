#include "game.h"

double fabs(double x);

s32 fn_800DF1AC(GameVec3 *from, GameVec3 *to, GameVec3 *point, s32 open)
{
    f32 tx;
    f32 ty;
    f32 tz;
    f32 d;

    d = to->x - from->x;
    if (fabs(d) <= 1.1920929e-07f) {
        tx = 0.0f;
    } else {
        tx = (point->x - from->x) / d;
    }
    d = to->y - from->y;
    if (fabs(d) <= 1.1920929e-07f) {
        ty = 0.0f;
    } else {
        ty = (point->y - from->y) / d;
    }
    d = to->z - from->z;
    if (fabs(d) <= 1.1920929e-07f) {
        tz = 0.0f;
    } else {
        tz = (point->z - from->z) / d;
    }
    if (open == 0) {
        if (tx >= 0.0f && tx <= 1.0f && ty >= 0.0f && ty <= 1.0f && tz >= 0.0f && tz <= 1.0f) {
            return 1;
        }
        return 0;
    }
    if (tx <= 1.0f && ty <= 1.0f && tz <= 1.0f) {
        return 1;
    }
    return 0;
}
