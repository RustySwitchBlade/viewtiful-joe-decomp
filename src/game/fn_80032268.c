#include "game_entity.h"

GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, const GameVec3* in, GameVec3* out);
void* fn_80129D10(int a, int b);

/* Flings every linked part outward (spawning a type-0x11C part into empty slots) */
void fn_80032268(GameEntity* entity) {
    u32 i;
    GameWorldObject* object;
    GameVec3 v;
    GameMatrix m;

    for (i = 0; i < 32; i++) {
        if (entity->links8B4[i] != NULL) {
            entity->flags9B6 &= ~1;
            object = (GameWorldObject*)entity->links8B4[i];
            object->valueD4 = 1;
            object->valueA4 = 2;
            object->valueB4 = 255.0f;
            entity->links8B4[i] = NULL;
        } else {
            object = fn_800C503C(0x11C, 4, entity->value84, 0);
            if (object == NULL) {
                continue;
            }
            object->value120 = 1;
        }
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
    fn_80129D10(0, 0x40);
    entity->state830 = 0;
    entity->state1041 = 0;
    entity->flags9B6 &= ~1;
}
