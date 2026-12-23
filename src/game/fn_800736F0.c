#include "game.h"
#include "game_entity.h"

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
s32 fn_8019D630(void);
f32 fn_8019D704(void);
s32 fn_80005378(s32, s32, f32);

/* Creates the objects 0x221 to 0x226 and 0x126 at the point fn_800067D0 computes from the entity, calls
   fn_80005378 and clears flags8C. */
void fn_800736F0(GameEntity *entity) {
    GameVec3 position;
    GameWorldObject *object;
    s16 i;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    for (i = 0; i <= 5; i++) {
        object = fn_800C513C(i + 0x221, 2, &position);
        if (object != NULL) {
            object->valueC4 = 0.97f;
            object->value70 = -1.3f;
            object->value88 = (f32)(i + 1) * 360.0f / 4096.0f;
            object->vector58.y = 20.0f - (f32)(i * (fn_8019D630() & 5));
            object->vector58.x = fn_8019D704() * (f32)(i + 1) * 15.0f;
            object->position90.z = 2.0f;
        }
    }
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.2f;
        object->position90.z = 4.0f;
    }
    fn_80005378(2, 0x3C, 20.0f);
    entity->flags8C = 0;
}
