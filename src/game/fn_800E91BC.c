#include "game_math.h"

f32 fn_801B56C8(f32 y, f32 x);

f32 fn_800E91BC(const GameVec3* a, const GameVec3* b) {
    f32 angle = fn_801B56C8(b->x - a->x, b->z - a->z);
    while (angle >= GAME_PI) {
        angle -= GAME_TAU;
    }
    while (angle <= -GAME_PI) {
        angle += GAME_TAU;
    }
    return angle;
}
