#include "game.h"
#include "game_entity.h"

typedef struct HitRecord {
    u8 pad0[0x38];
    u32 flags38;
} HitRecord;

GameEntity *fn_800A1D10(GameEntity *e);
GameEntity *fn_8019D610(u32 id, s32 bone);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_80129E1C(GameEntity *e, s32 a, s32 b);
void fn_800FE8C0(GameEntity *e, s32 a, s32 b);
HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                       f32 radius, u32 flags, s8 power);

#define PI 3.1415927f
#define TAU 6.2831855f

/*
 * Turns in place at a growing rate, then moves along its rotation towards the entity fn_800A1D10 returns, or towards
 * a point 100 above lbl_802C6280 when there is none, until valueA4 reaches 240 or state2C0 is set.
 */
void fn_800A5578(GameEntity *e) {
    GameMatrix m;
    GameVec3 vector;
    f32 speed = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    GameEntity *target = fn_800A1D10(e);
    GameEntity *bone;

    switch (e->state92) {
    case 0:
        e->value7C4 = 0.0f;
        fn_80129E1C(e, 0, 0);
        e->flags7A8 |= 0x10;
        e->state92++;
        break;
    case 1:
        e->transform.rotation.x += e->value7C4;
        while (e->transform.rotation.x >= PI) e->transform.rotation.x -= TAU;
        while (e->transform.rotation.x <= -PI) e->transform.rotation.x += TAU;
        e->value7C4 += speed * 0.008f;
        if (e->value7C4 > 0.48f) e->state92++;
        break;
    case 2:
        e->value7AC = 0.0f;
        e->angle7B0 = 0.0f;
        e->value7B4 = 16.0f;
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        e->value796 = 0;
        e->valueA4 = 0.0f;
        fn_80129E1C(e, 1, 0);
        e->state92++;
    case 3:
        if (target != 0) {
            bone = fn_8019D610(target->value84, 0);
            e->target7B8.x = target->transform.position.x + bone->transform.position.x;
            e->target7B8.y = target->transform.position.y + bone->transform.position.y;
            e->target7B8.z = target->transform.position.z + bone->transform.position.z;
        } else {
            e->target7B8.x = player->transform.position.x;
            e->target7B8.y = player->transform.position.y + 100.0f;
            e->target7B8.z = player->transform.position.z;
        }
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &vector);
        e->transform.position.x += vector.x * speed;
        e->transform.position.y += vector.y * speed;
        e->transform.position.z += vector.z * speed;
        e->valueA4 += speed;
        if (e->valueA4 >= 240.0f || e->state2C0 != 0) {
            fn_800FE8C0(e, 3, 0);
        } else {
            fn_800FE970(player, e, 0, 0, 20.0f, 0x2000, 10)->flags38 |= 0x20000;
        }
        break;
    }
}
