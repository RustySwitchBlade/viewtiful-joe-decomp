#include "game.h"

void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);

void fn_80194208(GameEntity *entity, f32 distance, f32 angle) {
    GameVec3 input;
    GameVec3 rotation;
    GameMatrix matrix;
    input.x = 0.0f;
    input.y = 0.0f;
    input.z = distance;
    rotation.x = 0.0f;
    rotation.y = angle;
    rotation.z = 0.0f;
    fn_800F89C4(matrix, rotation);
    PSMTXMultVec(matrix, &input, &rotation);
    *(f32 *)((u8 *)entity + 0x184) += rotation.x;
    *(f32 *)((u8 *)entity + 0x188) += rotation.y;
    *(f32 *)((u8 *)entity + 0x18C) += rotation.z;
}
