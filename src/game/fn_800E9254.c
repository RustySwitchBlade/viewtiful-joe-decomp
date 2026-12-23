#include "game_math.h"

f32 fn_801B56C8(f32 y, f32 x);

f32 fn_800E9254(const GameVec3* a, const GameVec3* b) {
    f32 dx = b->x - a->x;
    f32 dy = b->y - a->y;
    f32 angle = fn_801B56C8(dy, dx);
    while (angle >= GAME_PI) {
        angle -= GAME_TAU;
    }
    while (angle <= -GAME_PI) {
        angle += GAME_TAU;
    }
    return angle;
}
