#include "game.h"

extern f32 lbl_80338110;

void fn_80067D0C(GameEntity *entity);
void fn_80067DD0(GameEntity *entity);
void fn_80067FD8(GameEntity *entity, s32 state);
void fn_80068610(GameEntity *entity, f32, f32);
GameEntity *fn_8009F3C4(int, int, int, int, int, f32, f32, f32, f32, int, u8, u8);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
void PSMTXRotRad(GameMatrix, char, f32);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);

/*
 * State handler stepped by state92. Every 40 time units it spawns an entity at an offset turned by the entity's y
 * rotation, on alternating sides, four times in all, then waits 180 units. It ends early once the entity is less
 * than 100 above referenceY.
 */
void fn_80066E50(GameEntity *entity)
{
    GameVec3 offset;
    GameMatrix matrix;
    GameEntity *shot;
    s32 flags = 0;

    if (entity->transform.position.y < entity->referenceY + 100.0f) {
        fn_80067FD8(entity, 0);
        return;
    }
    if (entity->flags8C & 0x40) {
        flags |= 0x40;
    }
    fn_80067D0C(entity);
    fn_80067DD0(entity);

    switch (entity->state92) {
    case 0:
        if (entity->state94 == 0x97) {
            entity->flagsA14 |= 0x01000000;
        }
        entity->index9C = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 1:
        fn_80068610(entity, 0.0f, 0.5f);
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 >= 0.0f) {
            entity->index9C = 0;
            entity->valueA4 = 40.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 < 40.0f) {
            return;
        }
        entity->valueA4 = 0.0f;
        if (!(entity->index9C & 1)) {
            offset.x = -112.0f;
        } else {
            offset.x = 112.0f;
        }
        offset.y = 73.0f;
        offset.z = 100.0f;
        PSMTXRotRad(matrix, 'y', entity->transform.rotation.y);
        PSMTXMultVec(matrix, &offset, &offset);
        offset.x += entity->transform.position.x;
        offset.y += entity->transform.position.y;
        offset.z += entity->transform.position.z;
        shot = fn_8009F3C4(-1, flags + 0x96A007, 0x54, 0, 0xFF, entity->transform.rotation.y, offset.x, offset.y,
                           offset.z, 2, entity->value831, entity->group794);
        if (shot != NULL) {
            shot->transform.rotation.x = entity->transform.rotation.x;
            fn_800FE8D8(shot, 1, 1, 2, 0);
            shot->flags7A8 &= ~1;
            shot->angle7B0 = 3.0f;
            shot->value7B4 = 2.25f;
            shot->value7C4 = 5.0f;
        }
        fn_80129E1C(entity, 0xB, 0);
        entity->index9C++;
        if (entity->index9C > 3) {
            entity->valueA4 = 0.0f;
            fn_80067FD8(entity, -1);
            entity->state92++;
        }
        break;
    case 3:
        entity->valueA4 += lbl_80338110;
        if (entity->valueA4 < 180.0f) {
            return;
        }
        fn_800FE8C0(entity, 1, 0);
        break;
    }
}
