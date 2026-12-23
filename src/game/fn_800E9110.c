#include "game_math.h"

f32 fn_800E9110(const GameVec3* a, const GameVec3* b) {
    f32 y = b->y - a->y;
    return y * y;
}
