#include "game_math.h"

f32 fn_800E90A4(const GameVec3* a, const GameVec3* b) {
    GameVec3 delta;
    delta.x = b->x - a->x;
    delta.y = b->y - a->y;
    delta.z = b->z - a->z;
    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}
