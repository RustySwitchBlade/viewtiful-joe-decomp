#include "game.h"
#include "game_entity.h"

void* fn_80129D10(int a, int b);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);

/* Spawns the nine type-0x105 parts held in links834[0..8] */
void fn_80027E28(GameEntity* entity) {
    GameWorldObject* object;

    fn_80129D10(0, 0x46);
    entity->valueFB0 = 1800;
    if (lbl_803381B0->flagsAA4 & 0x08000000) {
        entity->valueFB0 = 3600;
    }
    if (entity->handle7FC == NULL) {
        entity->handle7FC = fn_80129D10(0, 0x49);
    }
    if (entity->links834[0] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0x4);
        entity->links834[0] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 4.5f;
        }
    }
    if (entity->links834[1] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0x1);
        entity->links834[1] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = 3.5f;
        }
    }
    if (entity->links834[2] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0xD);
        entity->links834[2] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 2.5f;
        }
    }
    if (entity->links834[3] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0xA);
        entity->links834[3] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 2.5f;
        }
    }
    if (entity->links834[4] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0xC);
        entity->links834[4] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 2.5f;
        }
    }
    if (entity->links834[5] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0x9);
        entity->links834[5] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 2.5f;
        }
    }
    if (entity->links834[6] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0x15);
        entity->links834[6] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 2.5f;
        }
    }
    if (entity->links834[7] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0x11);
        entity->links834[7] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 2.5f;
        }
    }
    if (entity->links834[8] == NULL) {
        object = fn_800C503C(0x105, 3, entity->value84, 0x5);
        entity->links834[8] = (GameEntity*)object;
        if (object != NULL) {
            object->position90.z = entity->value78 * 4.5f;
        }
    }
}
