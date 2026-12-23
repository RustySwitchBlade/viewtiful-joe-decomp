#include "game_math.h"

void PSVECNormalize(const GameVec3* input, GameVec3* output);

void fn_800EA3D0(GameVec3* input, GameVec3* output) {
    if (__builtin_fabs(input->x) <= 1.1920928955078125e-7 &&
        __builtin_fabs(input->y) <= 1.1920928955078125e-7 &&
        __builtin_fabs(input->z) <= 1.1920928955078125e-7) {
        output->x = 0.0f;
        output->y = 1.0f;
        output->z = 0.0f;
        return;
    }
    if (__builtin_fabs(input->x) <= 1.1920928955078125e-7) input->x = 0.0f;
    if (__builtin_fabs(input->y) <= 1.1920928955078125e-7) input->y = 0.0f;
    if (__builtin_fabs(input->z) <= 1.1920928955078125e-7) input->z = 0.0f;
    PSVECNormalize(input, output);
}
