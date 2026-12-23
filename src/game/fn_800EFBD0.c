#include "game.h"

/* The record fn_800DD9A0 takes. */
typedef struct HitBox {
    s32 id;
    GameVec3 position;
    GameVec3 rotation;
    GameVec3 size;
    u32 flags;
    u8 shape;
    u8 kind;
    u8 part2E;
    u8 value2F;
    u8 power;
    u8 pad31[3];
    u32 value34;
} HitBox;

void fn_800DD9A0(GameEntity *entity, HitBox *box);

void fn_800EFBD0(GameEntity *entity)
{
    HitBox boxes[2] = {
        {-1, {-60.0f, 100.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {10.0f, 100.0f, 0.0f},
         0x0F, 1, 4, 0xFF, 0, 10, {0, 0, 0}, 0},
        {-1, {-60.0f, 100.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {30.0f, 100.0f, 0.0f},
         0x0F, 1, 4, 0xFF, 0, 10, {0, 0, 0}, 0},
    };
    s16 i;

    *(GameVec3 *)&entity->value7AC = entity->transform.position;
    if (entity->state94 == 0x42) {
        for (i = 0; i <= 5; i++) {
            fn_800DD9A0(entity, &boxes[0]);
            boxes[0].position.x += 20.0f;
        }
        entity->flags8C |= 0x18000;
    } else if (entity->state94 == 0xA2) {
        for (i = 0; i <= 2; i++) {
            fn_800DD9A0(entity, &boxes[1]);
            boxes[1].position.x += 60.0f;
        }
        entity->flags8C |= 0x18000;
    }
    entity->kind90 = 1;
}
