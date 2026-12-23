#include "game_math.h"

f32 fn_800E93A0(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep) {
    return fn_800E9408(current, fn_800E9254(a, b), maxStep);
}
