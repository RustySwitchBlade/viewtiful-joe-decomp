#include "game_math.h"

f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep) {
    return fn_800E9408(current, fn_800E91BC(a, b), maxStep);
}
