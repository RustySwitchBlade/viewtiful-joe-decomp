#ifndef GAME_MATH_H
#define GAME_MATH_H
#include "types.h"

#define GAME_PI 3.1415927410125732f
#define GAME_TAU 6.2831854820251465f

typedef struct GameVec3 {
    f32 x, y, z;
} GameVec3;
typedef f32 GameMatrix[3][4];

typedef struct GameTransform {
    u8 pad0[0x5C];
    u32 flags5C;
    GameVec3 position;
    GameVec3 rotation;
} GameTransform;

f32 fn_800E91BC(const GameVec3* a, const GameVec3* b);
f32 fn_800E9254(const GameVec3* a, const GameVec3* b);
f32 fn_800E9408(f32 current, f32 target, f32 maxStep);
void fn_800EA3D0(GameVec3* input, GameVec3* output);
#endif
