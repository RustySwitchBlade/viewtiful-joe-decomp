#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80059CA4(GameEntity *);
void fn_80059D04(GameEntity *);

/*
 * State handler: sets rotation.y as fn_8005983C does and moves the entity at a fixed speed, raising its y from the
 * starting height by up to 60. Goes to state 2 on the same flags and screen edges; state 2 leaves the handler.
 */
void fn_80059A80(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameVec3 screen;

    entity->value7EC = step * 1.8f;
    switch (entity->state92) {
    case 0:
        if (entity->flags7A8 & 0x200) {
            fn_80059CA4(entity);
        }
        fn_800E348C(entity, 2, 0, 5, 2);
        entity->flags8C &= ~0x8000;
        entity->flags7A8 |= 0x10;
        entity->state830 = 0;
        if (entity->target820.z > entity->transform.position.z) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->target7B8.y = 0.0f;
        entity->angle7B0 = entity->transform.position.y;
        entity->state2C0 = 0;
        entity->state92++;
        /* fall through */
    case 1:
        fn_800E36CC(entity);
        entity->transform.position.y = entity->angle7B0 + entity->target7B8.y;
        entity->target7B8.y += step * 4.0f;
        if (entity->target7B8.y > 60.000004f) {
            entity->target7B8.y = 60.000004f;
        }
        entity->speed7F0 = -16.8f;
        fn_800FE808(entity, step * -16.8f, entity->transform.rotation.y);
        if (entity->state2C0 != 0 || (entity->flags174 & 0x20)) {
            entity->state92++;
        } else {
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, NULL, &screen, NULL, 0);
            fn_8019D768(screen, &screen);
            if (512.0f - step * 20.0f < screen.x || step * 20.0f > screen.x) {
                entity->state92++;
            }
        }
        fn_80059D04(entity);
        break;
    case 2:
        fn_800FE8C0(entity, 3, 0);
        break;
    }
}
