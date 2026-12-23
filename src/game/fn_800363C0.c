#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
/* passing the vector by value hands over the address of a copy; the definition reads it through a pointer */
void fn_800369B4(GameEntity* entity, f32 interval, f32 value, GameVec3 offset);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

/* Moves to referenceY and a z offset from the player over timerAC, then sets kind90 and state91 from flagsA14 */
void fn_800363C0(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    f32 z = 250.0f;
    GameEntity* player = &lbl_802C6280;
    int done = 0;
    f32 y;
    GameVec3 offset;

    switch (entity->state92) {
    case 0:
        y = entity->referenceY;
        entity->timerAC = 20.0f;
        if (entity->flagsA14 & 0x05000000) {
            z = 150.0f;
        }
        if ((entity->transform.rotation.y > 1.5707964f && player->transform.rotation.y > 1.5707964f) ||
            (entity->transform.rotation.y > 1.5707964f && player->transform.rotation.y < 1.5707964f)) {
            z = player->transform.position.z - z;
            entity->state93 = 1;
        } else if ((entity->transform.rotation.y < 1.5707964f && player->transform.rotation.y < 1.5707964f) ||
                   (entity->transform.rotation.y < 1.5707964f && player->transform.rotation.y > 1.5707964f)) {
            z = player->transform.position.z + z;
            entity->state93 = 2;
        }
        if (entity->flagsA14 & 0x2000) {
            z = player->position184.z + 250.0f;
        }
        if (entity->flagsA14 & 0x1000) {
            z = player->position184.z - 250.0f;
        }
        entity->target7B8.z = z;
        entity->target7B8.y = y;
        entity->state92++;
        break;
    case 1:
        entity->target7B8.z = (entity->target7B8.z - entity->transform.position.z) / entity->timerAC;
        entity->target7B8.y = (entity->target7B8.y - entity->transform.position.y) / entity->timerAC;
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x80000004, 0, 1, 6);
        } else {
            fn_800A42C4(entity, 0x80000001, 0, 1, 6);
        }
        entity->flags7A8 |= 0x30;
        entity->flags8C &= ~0x8000;
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 2:
        entity->transform.position.z += entity->target7B8.z * step;
        entity->transform.position.y += entity->target7B8.y * step;
        if (entity->transform.position.y <= entity->referenceY) {
            entity->transform.position.y = entity->referenceY;
        }
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.20943952f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        offset.x = 0.0f;
        offset.y = -1.0f;
        offset.z = -3.0f;
        fn_800369B4(entity, 3.0f, 10.0f, offset);
        if (entity->flagsA14 & 0x04000000) {
            if (entity->state93 == 1 && entity->transform.position.z - player->transform.position.z < -150.0f &&
                entity->transform.position.z - player->transform.position.z > -220.0f) {
                done = 1;
            }
            if (entity->state93 == 2 && entity->transform.position.z - player->transform.position.z > 150.0f &&
                entity->transform.position.z - player->transform.position.z < 220.0f) {
                done = 1;
            }
        }
        if (entity->flagsA14 & 0x01C00000) {
            if (entity->state93 == 1 && entity->transform.position.z - player->transform.position.z < -150.0f &&
                entity->transform.position.z - player->transform.position.z > -220.0f) {
                done = 1;
            }
            if (entity->state93 == 2 && entity->transform.position.z - player->transform.position.z > 150.0f &&
                entity->transform.position.z - player->transform.position.z < 220.0f) {
                done = 1;
            }
        }
        if ((entity->timerAC -= step) < 0.0f || (entity->flags174 & 0x10) || done) {
            entity->state92++;
        }
        break;
    case 3:
        entity->flags8C |= 0x8000;
        entity->flags7A8 &= ~0x30;
        entity->timer9D8 = 0.0f;
        fn_800FE8C0(entity, 1, 0);
        if (entity->flagsA14 & 0x04000000) {
            fn_800FE8C0(entity, 1, 2);
        }
        if (entity->flagsA14 & 0x02000000) {
            if (entity->flagsA14 & 0x00200000) {
                fn_800FE8D8(entity, 1, 7, 2, 1);
            } else {
                fn_800FE8C0(entity, 1, 7);
            }
        }
        if (entity->flagsA14 & 0x01000000) {
            if (entity->flagsA14 & 0x00200000) {
                fn_800FE8D8(entity, 1, 6, 2, 0);
            } else {
                fn_800FE8C0(entity, 1, 6);
            }
        }
        if (entity->flagsA14 & 0x00800000) {
            fn_800FE8C0(entity, 1, 10);
        }
        if (entity->flagsA14 & 0x00400000) {
            fn_800FE8D8(entity, 1, 10, 0, 1);
        }
        entity->flagsA14 &= ~0x07E00000;
        if (entity->transform.position.y > entity->referenceY + 100.0f) {
            fn_800FE8D8(entity, 1, 6, 2, 0);
        }
        if (entity->flagsA14 & 0x800) {
            fn_800FE8C0(entity, 1, 0x12);
        }
        break;
    }
}
