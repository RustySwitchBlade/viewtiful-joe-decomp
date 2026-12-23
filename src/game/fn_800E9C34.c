#include "game_entity.h"

void fn_800E9C34(GameWorldObject* object, const GameVec3* delta, int update) {
    if (object->unk258 == 0) {
        if (object->position.y <= object->referenceY + 25.0f) {
            object->position264.x += delta->x;
            object->position264.y += delta->y;
            object->position264.z += delta->z;
            object->position.x += delta->x;
            object->position.y += delta->y;
            object->position.z += delta->z;
            object->referenceY += delta->y;
        }
        object->value298 += delta->y;
        object->value50 += delta->y;
        object->flags2FC &= 0xFFFFFFFE;
    }
}
