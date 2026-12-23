#include "game.h"
#include "game_entity.h"

/* The fields of a GameWorldObject from 0x114, as object 0x9A uses them. */
typedef struct {
    u8 pad0[0xC];
    GameEntity* ownerC;
    u8 kind10;
    u8 state11;
    u8 state12;
    u8 state13;
    GameVec3 vector14;
    u8 pad20[0x2C - 0x20];
    f32 value2C;
    f32 value30;
} ObjectBlock114;

GameWorldObject* fn_800C513C(s32 type, s32 a, GameVec3* position);

/* If the player's position184 is at its referenceY, within 200 of the entity's in z and within 60 of the entity's
   referenceY, spawns three objects 0x9A 50 above it. Each gets the entity, a copy of its 0x90-0x93 bytes, a position 64
   to one side and a value30 of 0, 20 or 40. */
void fn_800A407C(GameEntity* entity, s32 mode) {
    GameEntity* player = &lbl_802C6280;
    GameVec3 position;
    GameWorldObject* object;
    ObjectBlock114* block;
    f32 dz;
    s8 i;

    dz = player->position184.z - entity->position184.z;
    if ((dz < 0.0f ? -dz : dz) > 200.0f) {
        return;
    }
    if (player->position184.y == player->referenceY && player->position184.y < entity->referenceY + 60.0f &&
        player->position184.y > entity->referenceY - 60.0f) {
        for (i = 0; i <= 2; i++) {
            position = player->position184;
            position.y += 50.0f;
            object = fn_800C513C(0x9A, 0x28, &position);
            if (object != NULL) {
                object->flags248 |= 0x40000;
                block = (ObjectBlock114*)&object->vector114;
                object->group24C = player->group794;
                block->ownerC = entity;
                block->kind10 = entity->kind90;
                block->state11 = entity->state91;
                block->state12 = entity->state92;
                block->state13 = entity->state93;
                if (entity->transform.rotation.y < 1.5707964f) {
                    position.z += 64.0f;
                } else {
                    position.z -= 64.0f;
                }
                block->vector14 = position;
                if (mode == 0) {
                    object->vector74.z = 3.1415927f;
                    object->value278 = 3.1415927f;
                }
                block->value2C = 10.0f;
                block->value30 = i * 20;
                object->position90.z = 0.3f;
                block->vector14.x = 1.0f;
                object->valueA5 = 3;
            }
        }
    }
}
