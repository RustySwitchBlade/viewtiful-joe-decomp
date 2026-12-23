#include "game.h"

int fn_80129E1C(GameEntity *entity, int sound, int b);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
s32 fn_8019D630(void);
f32 fn_8019D704(void);

/* Creates three objects at the entity's position, each with random y and z values in vector58. */
void fn_8006B374(GameEntity *entity)
{
    GameVec3 vector;
    GameWorldObject *object;
    u32 i;

    fn_80129E1C(entity, 1, 0);
    for (i = 0; i < 3; i++) {
        vector.x = 0.0f;
        object = NULL;
        switch (i) {
        case 0:
            vector.y = (f32)((fn_8019D630() & 3) * 3) + 8.0f;
            vector.z = fn_8019D704() * 10.0f;
            object = fn_800C513C(0x206, 2, &entity->transform.position);
            break;
        case 1:
            vector.y = (f32)((fn_8019D630() & 3) * 4) + 6.0f;
            vector.z = fn_8019D704() * 7.0f;
            object = fn_800C513C(0x234, 2, &entity->transform.position);
            break;
        case 2:
            vector.y = (f32)((fn_8019D630() & 7) * 3) + 6.0f;
            vector.z = -4.0f - (f32)((fn_8019D630() & 3) * 3);
            object = fn_800C513C(0x235, 2, &entity->transform.position);
            break;
        }
        if (object != NULL) {
            object->flags10C = 0x1040100;
            object->flags248 |= 0x40000;
            object->group24C = entity->group794;
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->position90.z = 2.3f;
            object->vector58.y = vector.y;
            object->vector58.z = vector.z * 1.2f;
            object->value88 = (f32)(i + 3) * 360.0f * (1.0f / 4096.0f);
        }
    }
    entity->flags8C &= ~0x9000;
    entity->flags7A8 |= 0x80000000;
}
