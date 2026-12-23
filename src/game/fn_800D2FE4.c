#include "game.h"

typedef struct Puff {
    u8 pad0[0x70];
    f32 rotation;
    u8 pad74[0xC];
    GameVec3 velocity;
    u8 pad8C[0x44];
    u32 flags;
    u8 padD4[0x4C];
    s16 tag;
} Puff;

Puff *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
void fn_800C52FC(Puff *effect, u32 a, int b, int c, int d, f32 e, f32 f, f32 g, f32 h);

Puff *fn_800D2FE4(s32 id, s32 x, s32 y, s32 z, f32 scale, s16 tag, f32 rotation, f32 speed)
{
    GameVec3 position;
    GameVec3 velocity;
    Puff *puff;

    position.x = x;
    position.y = y;
    position.z = z;
    velocity.z = speed;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    puff = fn_800C513C(id, 0x34, &position);
    if (puff != NULL) {
        puff->flags |= 0x20;
        puff->tag = tag;
        puff->rotation = rotation;
        puff->velocity = velocity;
        fn_800C52FC(puff, 0, 0xFE, 0x10, 0, 1.0f, scale, 0.0f, 0.0f);
    }
    return puff;
}
