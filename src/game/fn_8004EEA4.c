#include "game.h"
#include "game_entity.h"

int fn_80129E1C(GameEntity *entity, int sound, int b);
GameEntity *fn_8019D610(u32 id, s32 a);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
f32 fn_8019D704(void);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);

/* Creates three objects of consecutive types, from 0x2B9 (kind 0) or 0x2F8, at the entity's position plus that of
   fn_8019D610(value84, 7). The table's fourth pair is not read. */
void fn_8004EEA4(GameEntity *entity, int kind)
{
    static const f32 offsets[4][2] = { { 95.0f, 0.0f }, { 55.0f, -30.0f }, { 35.0f, 30.0f }, { 15.0f, 0.0f } };
    GameVec3 position;
    GameWorldObject *object;
    int i;

    for (i = 0; i < 3; i++) {
        if (kind == 0) {
            fn_80129E1C(entity, 0x2F, 1);
            PSVECAdd(&fn_8019D610(entity->value84, 7)->transform.position, &entity->transform.position, &position);
            object = fn_800C513C(i + 0x2B9, 2, &position);
        } else {
            fn_80129E1C(entity, 0xF, 1);
            PSVECAdd(&fn_8019D610(entity->value84, 7)->transform.position, &entity->transform.position, &position);
            object = fn_800C513C(i + 0x2F8, 2, &position);
        }
        if (object != NULL) {
            object->flags248 |= 0x40000;
            object->group24C = entity->group794;
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->position90.z = 1.3f;
            object->vector58.y = fn_8019D704() * 2.0f + 15.0f;
            object->vector58.z = fn_8019D704() * 5.0f;
            object->position.y += offsets[i][0];
            object->position.z += offsets[i][1];
            object->value88 = (i + 2) * 360.0f * (1.0f / 4096.0f);
        }
    }
    entity->flags17C &= ~0x4000000;
}
