#include "game_math.h"

f32 fn_800E9CF8(f32 first, f32 second);

f32 fn_800E92EC(const GameVec3* a, const GameVec3* b) {
    GameVec3 origin;
    f32 first;
    origin.z = origin.y = origin.x = 0.0f;
    first = fn_800E91BC(&origin, a);
    return fn_800E9CF8(first, fn_800E91BC(&origin, b));
}
