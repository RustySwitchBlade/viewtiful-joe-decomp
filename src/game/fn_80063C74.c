#include "game.h"

void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);

/* Spawns an entity at x = 0 and the entity's y and z, plus two offsets: one turned by the entity's rotation, one
   by rotation.y of the entity and its owner1068 added together. The spawned entity is then moved 200 units along
   its own direction, and its rotation.x is set from that move. */
void fn_80063C74(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 rotation;
    GameMatrix matrix;
    GameVec3 offset;
    GameVec3 previous;
    GameEntity *link = entity->link106C;
    GameEntity *shot;
    s32 id;

    rotation.x = 0.0f;
    rotation.y = entity->transform.rotation.y + entity->owner1068->transform.rotation.y;
    rotation.z = 0.0f;
    position.x = 0.0f;
    position.y = entity->transform.position.y;
    position.z = entity->transform.position.z;
    offset.x = 0.0f;
    offset.y = 102.0f;
    offset.z = 19.0f;
    fn_800F89C4(matrix, entity->transform.rotation);
    PSMTXMultVec(matrix, &offset, &offset);
    PSVECAdd(&offset, &position, &position);
    offset.x = 0.0f;
    offset.y = 31.0f;
    offset.z = 78.0f;
    fn_800F89C4(matrix, rotation);
    PSMTXMultVec(matrix, &offset, &offset);
    PSVECAdd(&offset, &position, &position);

    id = 0xD6;
    if (entity->state94 == 0x17) {
        id = 0x2F;
    }
    shot = fn_8009F4E8(-1, 0x162017, id, 1, 0xFF, 0x202, rotation.y, position.x, position.y, position.z, 0xFF, 0);
    if (shot != NULL) {
        shot->transform.rotation.x = link->transform.rotation.x;
        shot->transform.rotation.y = rotation.y;
        shot->transform.rotation.z = 0.0f;
        shot->owner7A4 = entity;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 200.0f;
        fn_800F89C4(matrix, shot->transform.rotation);
        PSMTXMultVec(matrix, &offset, &offset);
        previous = shot->transform.position;
        shot->transform.position.x += offset.x;
        shot->transform.position.y += offset.y;
        shot->transform.position.z += offset.z;
        shot->transform.rotation.x = -fn_800E9124(&previous, &shot->transform.position);
        shot->transform.rotation.y = 0.0f;
        shot->transform.rotation.z = 0.0f;
    }
}
