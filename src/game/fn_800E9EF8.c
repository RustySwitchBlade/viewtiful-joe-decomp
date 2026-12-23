#include "game_math.h"

void fn_800E9EF8(const GameVec3* previous, const GameVec3* current,
                 const GameVec3* next, GameVec3* out, f32 tension) {
    f32 scale = (1.0f - tension) * 0.5f;
    f32 middle = current->x;
    f32 middleY, middleZ;
    out->x = scale * ((middle - previous->x) + (next->x - middle));
    middleY = current->y;
    out->y = scale * ((middleY - previous->y) + (next->y - middleY));
    middleZ = current->z;
    out->z = scale * ((middleZ - previous->z) + (next->z - middleZ));
}
