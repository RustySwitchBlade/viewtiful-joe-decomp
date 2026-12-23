#include "game_math.h"

void fn_800F89C4(GameMatrix matrix, const GameVec3* rotation);
void PSMTXMultVec(GameMatrix matrix, const GameVec3* input, GameVec3* output);

void fn_800E9668(GameTransform* transform, const GameVec3* offset) {
    GameVec3 delta;
    GameMatrix matrix;
    GameVec3 rotation = transform->rotation;
    fn_800F89C4(matrix, &rotation);
    PSMTXMultVec(matrix, offset, &delta);
    transform->position.x += delta.x;
    transform->position.y += delta.y;
    transform->position.z += delta.z;
}
