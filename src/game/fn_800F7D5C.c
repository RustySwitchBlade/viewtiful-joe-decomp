#include "game.h"

/* The record fn_800DDA94 passes to fn_800DD9A0. */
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

void fn_800DDA94(GameEntity *entity, HitBox *box, s32 count);

void fn_800F7D5C(GameEntity *entity)
{
    HitBox front = {-1, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {100.0f, 100.0f, 0.0f},
                    15, 1, 4, 0, 0, 10, {0, 0, 0}, 0};
    HitBox side = {-1, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {100.0f, 100.0f, 0.0f},
                   1, 1, 4, 0, 0, 10, {0, 0, 0}, 0};

    if (entity->state91 == 0) {
        if (entity->state95 == 0) {
            front.size.x = entity->valueA4;
            front.size.y = entity->valueA8;
            fn_800DDA94(entity, &front, 1);
        }
        if (entity->state95 == 2) {
            side.size.x = entity->valueA4;
            side.size.y = entity->valueA8;
            fn_800DDA94(entity, &side, 1);
        }
        entity->state91++;
    }
}
