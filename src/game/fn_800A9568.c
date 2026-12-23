#include "game.h"

typedef struct Spark {
    u8 pad0[0x98];
    f32 size;
    u8 pad9C[0xC4 - 0x9C];
    f32 fade;
    u8 padC8[0x10C - 0xC8];
    u32 flags;
    u8 pad110[0x238 - 0x110];
    f32 life;
} Spark;

f32 fn_8019D6A4(void);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
Spark *fn_800C513C(s32 id, s32 tag, GameVec3 *position);
void fn_80129E1C(GameEntity *, s32, s32);

void fn_800A9568(GameEntity *entity)
{
    Spark *spark;

    entity->flags8C &= ~0x8000;
    if (entity->state830 != 0xFF) {
        entity->flags7A8 &= ~0x10;
    }
    *(u32 *)((u8 *)entity->objectFE0 + 0x10C) = 0;
    entity->objectFE0->valueB4 = 255.0f;
    entity->offset268.x = 0.0f;
    entity->offset268.y = fn_8019D6A4() * 5.0f + 20.0f;
    entity->offset268.z = 0.0f;
    {
        GameVec3 position = {0.0f, 20.0f, 0.0f};

        PSVECAdd(&entity->vector19C, &position, &position);
        spark = fn_800C513C(0x12E, 1, &position);
        if (spark != NULL) {
            spark->flags = 0x01040100;
            spark->fade = 0.9f;
            spark->size = 3.0f;
            spark->life = 10.0f;
        }
    }
    fn_80129E1C(entity, 11, 1);
    entity->state93 = 0;
    entity->state92++;
}
