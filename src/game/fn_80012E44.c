#include "game_entity.h"

GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800EA618(void* link, GameEntity* entity, int mode);

/* Spawns linked parts from a 0x80-terminated list into links8B4, scaled per kind */
void fn_80012E44(GameEntity* entity, int type) {
    int i = 0;
    s8 parts[10] = { 1, 2, 4, 0xC, 8, 0x13, 0x10, 0xF, 0x12, -1 };
    GameWorldObject* object;
    s8 part;
    f32 scale;

    if (entity->state94 == 8 || entity->state94 == 0x81 || entity->state94 == 0x4C) {
        scale = 1.4f;
    } else if (entity->state94 == 0x14) {
        scale = 1.55f;
    } else {
        scale = 1.0f;
    }
    while (!(parts[i] & 0x80)) {
        part = parts[i];
        object = fn_800C503C(type, 4, entity->value84, part);
        entity->links8B4[i] = (GameEntity*)object;
        if (object != NULL) {
            fn_800EA618(&object->unk258, entity, part);
            if (part == 4) {
                object->position.y = 20.0f;
                object->position.z = 10.0f;
                object->position90.z = 2.6f;
            } else if (part == 2) {
                object->position.y = 10.0f;
                object->position90.z = 2.0f;
            } else if (part == 1) {
                object->position.y = -10.0f;
                object->position90.z = 1.8f;
            } else {
                object->position90.z = 1.3f;
            }
            object->position90.z *= scale;
        }
        i++;
    }
}
