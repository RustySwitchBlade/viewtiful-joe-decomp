#include "game_math.h"

void PSVECSubtract(const GameVec3* a, const GameVec3* b, GameVec3* output);
void PSVECScale(const GameVec3* input, GameVec3* output, f32 scale);
void PSVECAdd(const GameVec3* a, const GameVec3* b, GameVec3* output);

void fn_800E9D5C(const GameVec3* a, const GameVec3* b, GameVec3* output, f32 distance) {
    GameVec3 direction;
    PSVECSubtract(b, a, &direction);
    fn_800EA3D0(&direction, &direction);
    PSVECScale(&direction, &direction, distance);
    PSVECAdd(&direction, a, output);
}
