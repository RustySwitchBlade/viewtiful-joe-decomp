#include "game.h"
#include "game_entity.h"

typedef struct HitBox {
    u8 pad0[0x38];
} HitBox;

typedef struct HitRecord {
    u8 pad0[0x3F];
    u8 value3F;
} HitRecord;

extern HitBox lbl_80225A94[];

int fn_80129E1C(GameEntity *entity, int sound, int b);
GameEntity *fn_800A1CC4(GameEntity *self, int kind);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_8019C7CC(GameEntity *entity);
HitRecord *fn_800DD9A0(GameEntity *entity, const HitBox *box);

/*
 * Turns rotation.x by target7B8.x and keeps it within PI, calls fn_80129E1C every 50 units of time and
 * moves the entity 14 towards a point 220 above the entity of kind 1 (0xB3 if modeC8C is 5) that
 * fn_800A1CC4 finds. Calls fn_8019C7CC if there is none or its flag7D0 is set; otherwise runs the four boxes
 * of lbl_80225A94, doubling value3F of what they return if modeC8C is 5.
 */
void fn_800F29F0(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;
    GameVec3 step;
    GameVec3 angle;
    GameVec3 goal;
    GameMatrix matrix;
    GameEntity *target;
    HitRecord *hit;
    u32 i;

    entity->transform.rotation.x += entity->target7B8.x * dt;
    while (entity->transform.rotation.x >= 3.1415927f) {
        entity->transform.rotation.x -= 6.2831855f;
    }
    while (entity->transform.rotation.x <= -3.1415927f) {
        entity->transform.rotation.x += 6.2831855f;
    }
    entity->timerAC += dt;
    if (entity->timerAC >= 50.0f) {
        fn_80129E1C(entity, 1, 0);
        entity->timerAC = 0.0f;
    }

    if (lbl_803381B0->modeC8C == 5) {
        target = fn_800A1CC4(NULL, 0xB3);
    } else {
        target = fn_800A1CC4(NULL, 1);
    }
    if (target != NULL) {
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = 14.0f;
        goal.x = target->transform.position.x;
        goal.y = target->transform.position.y + 220.0f;
        goal.z = target->transform.position.z;
        angle.x = -fn_800E9124(&entity->transform.position, &goal);
        angle.y = 0.0f;
        angle.z = 0.0f;
        fn_800F89C4(matrix, angle);
        PSMTXMultVec(matrix, &step, &step);
        entity->transform.position.x += step.x * dt;
        entity->transform.position.y += step.y * dt;
        entity->transform.position.z += step.z * dt;

        if (target->flag7D0 != 0) {
            fn_8019C7CC(entity);
        } else {
            for (i = 0; i < 4; i++) {
                hit = fn_800DD9A0(entity, &lbl_80225A94[i]);
                if (lbl_803381B0->modeC8C == 5 && hit != NULL) {
                    hit->value3F <<= 1;
                }
            }
        }
    } else {
        fn_8019C7CC(entity);
    }
}
