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
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_800F2DC4(GameEntity *entity);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
HitRecord *fn_800DD9A0(GameEntity *entity, const HitBox *box);

/*
 * Turns rotation.x by target7B8.x and keeps it within PI, calls fn_80129E1C every 50 units of time,
 * moves the entity 14 (28 if modeC8C is 5) along the angle in value7AC and 1.5 towards lbl_802C6280. Calls
 * fn_800FE8C0 after 300 units of time or once value796 is set; without value796 it runs the four boxes of
 * lbl_80225A94, doubling value3F of what they return if modeC8C is 5.
 */
void fn_800F26F0(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameVec3 step;
    GameVec3 angle;
    GameMatrix matrix;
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

    step.x = 0.0f;
    step.y = 0.0f;
    if (lbl_803381B0->modeC8C == 5) {
        step.z = 28.0f;
    } else {
        step.z = 14.0f;
    }
    angle.x = entity->value7AC;
    angle.y = 0.0f;
    angle.z = 0.0f;
    fn_800F89C4(matrix, angle);
    PSMTXMultVec(matrix, &step, &step);
    entity->transform.position.x += step.x * dt;
    entity->transform.position.y += step.y * dt;
    entity->transform.position.z += step.z * dt;

    step.x = 0.0f;
    step.y = 0.0f;
    step.z = 1.5f;
    angle.x = -fn_800E9124(&entity->transform.position, &player->transform.position);
    angle.y = 0.0f;
    angle.z = 0.0f;
    fn_800F89C4(matrix, angle);
    PSMTXMultVec(matrix, &step, &step);
    entity->transform.position.x += step.x * dt;
    entity->transform.position.y += step.y * dt;
    entity->transform.position.z += step.z * dt;

    fn_800F2DC4(entity);
    entity->valueA4 += dt;
    if (entity->valueA4 >= 300.0f) {
        fn_800FE8C0(entity, 1, 1);
    }
    if (entity->value796 != 0) {
        fn_800FE8C0(entity, 1, 1);
    } else {
        for (i = 0; i < 4; i++) {
            hit = fn_800DD9A0(entity, &lbl_80225A94[i]);
            if (lbl_803381B0->modeC8C == 5 && hit != NULL) {
                hit->value3F <<= 1;
            }
        }
    }
}
