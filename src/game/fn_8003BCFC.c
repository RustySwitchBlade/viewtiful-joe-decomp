#include "game_entity.h"

void fn_8019CAC0(void* object);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, const GameVec3* in, GameVec3* out);

/* Releases the linked parts; parts of kind 0x11E/0x11F are flung outward instead */
void fn_8003BCFC(GameEntity* entity) {
    u32 i;
    GameWorldObject* object;
    GameVec3 v;
    GameMatrix m;
    register int zero asm("r0");

    for (i = 0; i < 32; i++) {
        object = (GameWorldObject*)entity->links8B4[i];
        if (object == NULL) {
            continue;
        }
        if ((u32)(object->kind224 - 0x11E) > 1) {
            fn_8019CAC0(object);
            entity->links8B4[i] = NULL;
            continue;
        }
        object->valueD4 = 30;
        object->valueA4 = 2;
        object->valueB4 = 255.0f;
        entity->links8B4[i] = NULL;
        v.x = entity->transform.rotation.y - (f32)(i & 7) * 0.7853982f;
        v.y = 0.0f;
        v.z = 0.0f;
        while (v.x >= 3.1415927f) {
            v.x -= 6.2831855f;
        }
        while (v.x <= -3.1415927f) {
            v.x += 6.2831855f;
        }
        fn_800F89C4(m, v);
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 20.0f;
        PSMTXMultVec(m, &v, &object->vector58);
        object->position90.z *= 0.8f;
        object->value9C = 0.02f;
        object->value68 = -(object->vector58.y / 20.0f);
        object->value6C = -(object->vector58.z / 20.0f);
    }
    zero = 0;
    entity->value1050 = zero;
    entity->state830 = zero;
    entity->state1041 = zero;
}
