#include "game.h"
#include "game_entity.h"

extern const u8 lbl_80226118[];

void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns the entity about x and y and moves it along z by offset268.z. States 1 and 3 bring that step to zero, states 2
 * and 4 move back until it is past the starting value, which state 0 keeps in offset268.y. */
void fn_800F6FBC(GameEntity* entity) {
    entity->valueA4 += lbl_803381B0->value52484;
    entity->transform.rotation.x += 0.08726646f;
    while (entity->transform.rotation.x >= 3.1415927f) {
        entity->transform.rotation.x -= 6.2831855f;
    }
    while (entity->transform.rotation.x <= -3.1415927f) {
        entity->transform.rotation.x += 6.2831855f;
    }
    entity->transform.rotation.y += 0.08726646f;
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    fn_800DD9A0(entity, lbl_80226118);
    switch (entity->state91) {
    case 0:
        entity->offset268.y = entity->offset268.z;
        if (entity->offset268.z < 0.0f) {
            entity->state91 = 1;
        } else {
            entity->state91 = 3;
        }
        break;
    case 1:
        entity->transform.position.z += entity->offset268.z;
        entity->offset268.z += 0.1f;
        if (entity->offset268.y * entity->offset268.z < 0.0f) {
            fn_800FE8C0(entity, 2, 0);
        }
        break;
    case 2:
        entity->transform.position.z -= entity->offset268.z;
        entity->offset268.z -= 0.1f;
        if (entity->offset268.z < entity->offset268.y) {
            fn_800FE8C0(entity, 2, 0);
        }
        break;
    case 3:
        entity->transform.position.z += entity->offset268.z;
        entity->offset268.z -= 0.1f;
        if (entity->offset268.y * entity->offset268.z < 0.0f) {
            fn_800FE8C0(entity, 2, 0);
        }
        break;
    case 4:
        entity->transform.position.z -= entity->offset268.z;
        entity->offset268.z += 0.1f;
        if (entity->offset268.z > entity->offset268.y) {
            fn_800FE8C0(entity, 2, 0);
        }
        break;
    }
}
