#include "game.h"

/* Apply a displacement to matching entities and, optionally, world objects. */
void fn_800E9730(s32 id, const GameVec3* delta, int mode, u32 flags) {
    /* Register bindings preserve ProDG loop allocation and comparison placement. */
    register int update __asm__("r29") = mode;
    GameEntity* entities[256];
    f32 limit = lbl_803381B0->value52484;
    u32* active = (u32*)((u8*)lbl_803381B0 + 0x4C2E0);
    int count;
    s16 i = 0;
    GameEntity* entity;
    GameWorldObject* object;
    int offset;
    Game* game;
    count = fn_800EA708(entities, 0x2003, 0x80);
    for (i = 0; i < count; i++) {
        int index = i * sizeof(GameEntity*);
        register GameEntity** list __asm__("r9") = entities;
        register s32 entityId __asm__("r11");
        entity = *(GameEntity**)((u32)list + index);
        entityId = entity->id30C;
        if (entityId == id) {
            if (entity->state97 != 1 ||
                (entity->state7E7 == 0 && entity->value7EC < limit * 1.8f)) {
                fn_800E9AD8(entity, delta, update);
            } else {
                entity->value1B8 += delta->y;
                entity->value260 += delta->y;
                if (update == 1) {
                    game = lbl_803381B0;
                    game->position19E8.y += delta->y;
                    game->position1AB8.y += delta->y;
                    if (!(entity->flags174 & 0x21)) {
                        game->position19E8.x += delta->x;
                        game->position19E8.z += delta->z;
                        game->position1AB8.x += delta->x;
                        game->position1AB8.z += delta->z;
                    }
                }
            }
        }
    }
    if (flags & 1) {
        for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                offset = i * sizeof(GameWorldObject);
                object = (GameWorldObject*)((u32)lbl_803381B0->worldObjects + offset);
                if (object->flagsD0 & 0x1000) goto next_object;
                if (object->flagsD0 & 0x200000) goto next_object;
                if (!(object->flags300 & 1)) goto next_object;
                if (object->id374 != id) goto next_object;
                fn_800E9C34(object, delta, update);
            }
next_object:
            ;
        }
    }
}
