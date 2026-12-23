#include "game.h"

GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);

/* Creates a world object of type 0x128 on node `id` of the list at value84 and sets its x and z position from v. */
void fn_80080DB4(GameEntity *entity, int id, GameVec3 *v) {
    GameWorldObject *object = fn_800C503C(0x128, 1, entity->value84, id);

    if (object != NULL) {
        object->flags10C = 0x1040100;
        object->position.x = v->x;
        object->position.z = v->z;
        object->position90.z = 1.2f;
        object->vector58.y = 1.7f;
        object->value9C = 0.05f;
    }
}
