#include "game.h"
#include "game_entity.h"

GameWorldObject* fn_800C503C(s32, s32, s32, s32);

GameWorldObject* fn_80058758(GameEntity* entity) {
    GameWorldObject* object = fn_800C503C(0x240, 0, entity->value84, 0);

    if (object != NULL) {
        object->flagsD0 |= 0x6000;
        object->valueD4 = 0xFFFF;
        object->value10B = 4;
        object->position.x = 10.0f;
        object->value88 = -0.0043945313f;
        object->position90.z = 2.3f;
    }
    return object;
}
