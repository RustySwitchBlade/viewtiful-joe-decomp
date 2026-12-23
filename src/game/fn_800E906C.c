#include "game_math.h"

f32 sqrtf(f32 value);

f32 fn_800E906C(const GameVec3* vector) {
    return sqrtf(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
}
