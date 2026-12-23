#include "game.h"
#include "game_entity.h"

GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_8019CAC0(GameEntity* entity);

/* Respawns the ten linked parts in links8B4 */
void fn_8003B2D8(GameEntity* entity, int type) {
    s8 i = 0;
    s8 count = 10;
    s16 parts[10] = { 1, 2, 3, 4, 11, 7, 15, 16, 18, 19 };
    GameWorldObject* object;

    if (lbl_803381B0->flagsA70 & 0x08000000) {
        return;
    }
    do {
        if (entity->links8B4[i] != NULL) {
            fn_8019CAC0(entity->links8B4[i]);
        }
        object = fn_800C503C(type, 4, entity->value84, parts[i]);
        entity->links8B4[i] = (GameEntity*)object;
        if (object != NULL) {
            if (parts[i] == 4) {
                object->position.x = 0.0f;
                object->position.y = 20.0f;
                object->position.z = 0.0f;
                object->position90.z = entity->scale80 * 2.8f;
            } else if (parts[i] == 1) {
                object->position90.z = entity->scale80 * 2.8f;
            } else {
                object->position90.z = entity->scale80 * 1.8f;
            }
        }
        i++;
    } while (i < count);
}
