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
 * State handler: sets rotation.y to 0 or pi depending on which side of the entity target820 is on z, then moves the
 * entity along it with speed7F0 and raises value7EC each frame. Goes to state 2 when state2C0 or bit 0x20 of
 * flags174 is set, when the projected position is within step * 20 of the left or right screen edge, or when the
 * entity is at or below referenceY with state7E7 clear; state 2 leaves the handler.
 */
void fn_8005983C(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameVec3 screen;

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
        entity->state7E7 = 2;
        entity->value7EC = 24.0f;
        entity->speed7F0 = -16.8f;
        entity->flags7E8 = 0x80000100;
        entity->state2C0 = 0;
        entity->state92++;
        /* fall through */
    case 1:
        if (entity->state2C0 != 0 || (entity->flags174 & 0x20)) {
            entity->state92 = 2;
        } else {
            fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, NULL, &screen, NULL, 0);
            fn_8019D768(screen, &screen);
            if (512.0f - step * 20.0f < screen.x || step * 20.0f > screen.x) {
                entity->state92 = 2;
            }
        }
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            entity->state92 = 2;
        }
        fn_80059D04(entity);
        break;
    case 2:
        fn_800FE8C0(entity, 3, 0);
        break;
    }
    fn_800E36CC(entity);
    if (entity->value7EC > 0.0f) {
        entity->value7EC += step * 1.4f;
    } else {
        entity->value7EC += step * 0.7f;
    }
    fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
}
