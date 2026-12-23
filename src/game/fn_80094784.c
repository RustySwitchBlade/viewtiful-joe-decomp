#include "game.h"
#include "game_entity.h"

extern f32 lbl_8033814C;
void fn_80094978(GameEntity* entity, u16 size);

/* Counts countA2 (0..3) down on a timer and eases three values of the linked object towards that count's table entries */
void fn_80094784(GameEntity* entity) {
    f32 tableX[4] = {0.1f, 0.4f, 1.0f, 1.5f};
    f32 tableY[4] = {0.1f, 0.4f, 1.0f, 2.5f};
    f32 tableHeight[4] = {0.0f, 90.0f, 115.0f, 175.0f};
    GameWorldObject* object = entity->objectFE0;

    if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
        entity->timerB0 += lbl_8033814C;
        if (entity->timerB0 > entity->timerAC && entity->countA2 > 0) {
            entity->countA2--;
            entity->timerB0 = 0.0f;
            if (object != NULL) {
                fn_80094978(entity, entity->countA2);
            }
        }
    }
    if (entity->countA2 <= 0) {
        entity->countA2 = 0;
        entity->flagsA14 &= ~0x10000000;
    }
    if (entity->countA2 > 2) {
        entity->countA2 = 3;
        entity->flagsA14 |= 0x10000000;
    }
    if (object != NULL) {
        object->position90.x += (tableX[entity->countA2] - object->position90.x) / 3.0f;
        object->position90.y += (tableY[entity->countA2] - object->position90.y) / 3.0f;
        object->position.y += (tableHeight[entity->countA2] - object->position.y) / 3.0f;
        if (entity->countA2 == 0) {
            object->flagsD0 |= 0x1000;
        } else {
            object->flagsD0 &= ~0x1000;
        }
    }
}
