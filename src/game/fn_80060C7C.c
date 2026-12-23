#include "game.h"
#include "game_entity.h"

extern u8 lbl_802180DC[];
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800DD14C(GameEntity *entity, GameVec3 *offset, f32 *height, u32 *value, s32 refresh);
f32 fn_800E9F74(f32 value, int mode);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
void fn_8006186C(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
u32 fn_8019D630(void);
void fn_800FE8C0(GameEntity *, s32, s32);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);

/* Three steps in state93: set up, count valueA4 down, then turn to angle2EC and move up and down
 * (angle7B0 is the y step) until the entity is below referenceY. */
void fn_80060C7C(GameEntity *entity) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    f32 height;
    u32 value;

    switch (entity->state93) {
    case 0:
        fn_800E348C(entity, 1, 0, 0x11, 2);
        if (player->transform.position.z > entity->transform.position.z) {
            entity->angle2EC = 0.0f;
        } else {
            entity->angle2EC = 3.1415927f;
        }
        entity->valueA4 = 6.0f;
        entity->flag7D0 = 0;
        entity->state93++;
    case 1:
        if (entity->valueA4 <= 0.0f) {
            GameVec3 offset;

            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 80.0f;
            fn_800DD14C(entity, &offset, &height, &value, 0);
            entity->angle7B0 = height * 0.125f;
            if (entity->angle7B0 < 20.0f) {
                entity->angle7B0 = 20.0f;
            }
            if (player->kind90 == 1 && player->state91 == 5) {
                entity->angle7B0 += 5.0f;
            }
            entity->state93++;
        } else {
            entity->valueA4 = fn_800E9F74(entity->valueA4 - step, 2);
        }
        break;
    case 2: {
        f32 gravity = step + step;

        entity->value7EC = step * 1.8f;
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.034906585f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, step * 8.0f, entity->transform.rotation.y);
        entity->transform.position.y += entity->angle7B0 * step;
        entity->angle7B0 -= gravity;
        fn_8006186C(entity);
        if (entity->value260 - entity->transform.position.y > 0.0f) {
            fn_800DD9A0(entity, lbl_802180DC);
        }
        if (entity->angle7B0 < 0.0f && entity->flag7D0 == 0) {
            entity->flag7D0 = 1;
            if (fn_8019D630() & 1) {
                /* The original does this too: height was set by step 1, in an earlier call, so this
                 * reads whatever that stack slot holds now. */
                entity->angle7B0 = height * 0.125f;
                if (entity->angle7B0 < 20.0f) {
                    entity->angle7B0 = 20.0f;
                }
            }
        }
        if (entity->transform.position.y < entity->referenceY) {
            GameVec3 position = {0.0f, 20.0f, 0.0f};
            GameWorldObject *object;

            fn_800FE8C0(entity, 1, 0);
            entity->transform.position.y = entity->referenceY;
            PSVECAdd(&entity->vector19C, &position, &position);
            object = fn_800C513C(0x12E, 1, &position);
            if (object != NULL) {
                object->flags10C = 0x1040100;
                object->valueC4 = 0.9f;
                object->position90.z = 1.0f;
                object->value238 = 10.0f;
            }
            entity->transform.rotation.x = 0.0f;
        }
        break;
    }
    }
    fn_800E36CC(entity);
}
