#include "game_math.h"

f32 fn_800E90EC(const GameVec3* a, const GameVec3* b) {
    f32 x = b->x - a->x;
    f32 z = b->z - a->z;
    return x * x + z * z;
}
