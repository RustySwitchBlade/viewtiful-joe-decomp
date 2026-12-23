#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f
#define HALF_PI 1.5707964f
#define TAU 6.2831855f

extern u8 lbl_8021F1B0[];

void fn_800067D0(s8, u32, const GameVec3 *, const GameVec3 *, const GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800DD9A0(GameEntity *, const void *);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);

/* A state machine run on state92. State 0 sets angle2EC, flags7E8 and the timer valueA4; state 1 moves the entity along
 * angle2EC until it is at most 35 above referenceY with state7E7 clear and value7EC not positive. Every state then turns
 * the entity toward an angle taken from position19E8, and calls fn_800FE8C0 when the timer runs out or value796 is
 * set. */
void fn_800BD1F8(GameEntity *entity)
{
    GameVec3 position;
    GameVec3 rotation;
    f32 step = lbl_803381B0->value52484;
    f32 angle;

    switch (entity->state92) {
    case 0:
        entity->state7E7 = 1;
        if (entity->transform.rotation.y < HALF_PI) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = PI;
        }
        entity->angle2EC = entity->transform.rotation.y;
        entity->flags7E8 = 0x80000100;
        if (entity->angle2EC <= HALF_PI) {
            entity->flags7E8 = 0x82000100;
        } else {
            entity->flags7E8 = 0x81000100;
        }
        entity->value796 = 0;
        entity->valueA4 = 120.0f;
        entity->state92++;
        /* fall through */
    case 1:
        fn_800FE808(entity, entity->speed7F0 * step, entity->angle2EC);
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_8021F1B0);
        }
        if (entity->transform.position.y <= entity->referenceY + 35.0f && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            entity->state92++;
        } else {
            entity->value7EC += step * (entity->value7EC > 0.0f ? 1.4f : 0.7f);
        }
        /* fall through */
    case 2:
        fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                    &entity->transform.rotation, NULL, &position, &rotation, 0);
        angle = fn_800E91BC(&position, &lbl_803381B0->position19E8) + HALF_PI;
        entity->transform.rotation.y += fn_800E93E8(rotation.y, angle, step * 0.41887903f);
        while (entity->transform.rotation.y >= PI) {
            entity->transform.rotation.y -= TAU;
        }
        while (entity->transform.rotation.y <= -PI) {
            entity->transform.rotation.y += TAU;
        }
        entity->valueA4 -= step;
        if (entity->valueA4 <= 0.0f) {
            fn_800FE8C0(entity, 3, 0);
        }
        if (entity->value796 != 0) {
            fn_800FE8C0(entity, 3, 0);
        }
        break;
    }
}
