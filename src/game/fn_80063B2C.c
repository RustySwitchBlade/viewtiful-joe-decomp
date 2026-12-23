#include "game.h"

typedef struct Matrix {
    f32 m[3][4];
} Matrix;

typedef struct Effect {
    u8 pad0[0x58];
    GameVec3 position;
} Effect;

void PSMTXMultVec(Matrix *m, GameVec3 *src, GameVec3 *dst);
Effect *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
void fn_800C52FC(Effect *effect, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);

void fn_80063B2C(Matrix *mtx, f32 z, f32 offset, f32 scale)
{
    GameVec3 v;
    Matrix rotation;
    Effect *effect;

    v.z = z;
    v.x = 0.0f;
    v.y = 0.0f;
    PSMTXMultVec(mtx, &v, &v);
    rotation = *mtx;
    rotation.m[0][3] = 0.0f;
    rotation.m[1][3] = 0.0f;
    rotation.m[2][3] = 0.0f;
    effect = fn_800C513C(0x128, 0, &v);
    if (effect != NULL) {
        fn_800C52FC(effect, 0x8000, 0xF0, 2, 2, 0.96f, scale, 0.06f, 0.0f);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = offset;
        PSMTXMultVec(&rotation, &v, &v);
        effect->position.x = v.x;
        effect->position.y = v.y;
        effect->position.z = v.z;
    }
}
