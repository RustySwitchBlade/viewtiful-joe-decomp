#include "game.h"
#include "game_entity.h"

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

void fn_800BF128(GameEntity *entity, GameVec3 position, GameVec3 vector);
void *fn_800DD9A0(GameEntity *entity, HitBox *box);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/*
 * Lowers position.x by 6 per call and moves y and z by state95. Calls fn_800BF128 each time timerAC passes 5 while
 * position.x is above -250, then passes two rows of five boxes to fn_800DD9A0, one with rising and one with falling x
 * positions.
 */
void fn_800BEDA0(GameEntity *entity)
{
    GameVec3 offset = {0.7f, 0.2f, 1.0f};
    GameVec3 vector = {0.0f, 0.0f, 0.0f};
    f32 step = lbl_803381B0->value52484;
    HitBox boxes[2] = {
        {-1, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {30.0f, 30.0f, 30.0f}, 1, 0, 0, 0, 0, 10, {0, 0, 0}, 0},
        {-1, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {30.0f, 30.0f, 30.0f}, 1, 0, 0, 0, 0, 10, {0, 0, 0}, 0},
    };
    s16 i;

    switch (entity->state91) {
    case 0:
        entity->valueA4 += 0.5f;
        if (entity->valueA4 > 15.0f) {
            entity->state91++;
        }
        /* fallthrough */
    case 1:
        offset.x *= entity->valueA4;
        offset.y *= entity->valueA4;
        vector.y = entity->valueA8;
        entity->timerAC += step;
        if (entity->timerAC > 5.0f) {
            entity->timerAC = 0.0f;
            if (entity->transform.position.x > -250.0f) {
                fn_800BF128(entity, offset, vector);
            }
        }
        entity->transform.position.x -= 6.0f;
        if (entity->transform.position.x < -300.0f) {
            fn_800FE8C0(entity, 3, 0);
        }
        break;
    }

    switch (entity->state95) {
    case 0:
        entity->transform.position.y += 6.0f;
        if (entity->transform.position.y > 300.0f) {
            entity->transform.position.y = 300.0f;
        }
        break;
    case 1:
        entity->transform.position.y -= 6.0f;
        if (entity->transform.position.y < 50.0f) {
            entity->transform.position.y = 50.0f;
        }
        break;
    case 2:
        entity->transform.position.z += 6.0f;
        if (entity->transform.position.z > entity->value7B4 + 160.0f) {
            entity->transform.position.z = entity->value7B4 + 160.0f;
        }
        entity->transform.position.y += 6.0f;
        if (entity->transform.position.y > 300.0f) {
            entity->transform.position.y = 300.0f;
        }
        break;
    case 3:
        entity->transform.position.z -= 6.0f;
        if (entity->transform.position.z < entity->value7B4 + -160.0f) {
            entity->transform.position.z = entity->value7B4 + -160.0f;
        }
        entity->transform.position.y += 6.0f;
        if (entity->transform.position.y > 300.0f) {
            entity->transform.position.y = 300.0f;
        }
        break;
    }

    boxes[0].position.x += 35.0f;
    boxes[1].position.x -= 35.0f;
    for (i = 0; i <= 4; i++) {
        fn_800DD9A0(entity, &boxes[0]);
        boxes[0].position.x += 70.0f;
        fn_800DD9A0(entity, &boxes[1]);
        boxes[1].position.x -= 70.0f;
    }
}
