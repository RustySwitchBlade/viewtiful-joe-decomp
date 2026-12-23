#include "game.h"

/* Moves the entities whose id30C is id by a step scaled by value52484: along +z while their z is in
   one of the first two ranges, along -y and +z while it is in one of the last two. An entity
   whose state97 is 1 and whose state7E7 or value7EC is not 0 only gets the y step, added to value1B8 and value260. */
void fn_80155970(s32 id) {
    GameEntity *entities[256];
    f32 step = lbl_803381B0->value52484 * 0.5f;
    GameVec3 flat = {0.0f, 0.0f, step * 4.0f};
    GameVec3 slope = {0.0f, step * -4.0f, step * 4.0f};
    s16 i = 0;
    s32 inside = 0;
    s32 count = fn_800EA708(entities, 0x2003, 128);
    GameVec3 *delta = NULL;

    for (; i < count; i++) {
        GameEntity *entity = entities[i];

        if ((entity->position184.z > 7950.0f && entity->position184.z < 10127.0f)
            || (entity->position184.z > 10640.0f && entity->position184.z < 12810.0f)) {
            inside = 1;
            delta = &flat;
        }
        if ((entity->position184.z > 5260.0f && entity->position184.z < 7440.0f)
            || (entity->position184.z > 13310.0f && entity->position184.z < 15490.0f)) {
            inside = 1;
            delta = &slope;
        }
        if (entity->id30C == id && inside == 1) {
            if (entity->state97 != 1 || (entity->state7E7 == 0 && entity->value7EC == 0.0f)) {
                fn_800E9AD8(entity, delta, 0);
            } else {
                entity->value1B8 += delta->y;
                entity->value260 += delta->y;
            }
        }
        inside = 0;
    }
}
