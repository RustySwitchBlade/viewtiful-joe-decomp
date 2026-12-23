#include "game.h"
#include "game_entity.h"

f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 fn_80032CF8(GameEntity *e);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_80129E1C(GameEntity *e, s32 a, s32 b);
void fn_800FE8C0(GameEntity *e, s32 a, s32 b);
void fn_800DD9A0(GameEntity *e, void *table);
void fn_800A5158(GameEntity *e);
extern u8 lbl_8021D940[];

#define PI 3.1415927f
#define TAU 6.2831855f

/*
 * Moves the entity along its rotation in four states: towards target7B8, turning in place at a growing rate, then
 * towards a point set from lbl_802C6280 until valueA4 reaches 180.
 */
void fn_800A51BC(GameEntity *e) {
    GameMatrix m;
    GameVec3 vector;
    f32 speed = lbl_803381B0->value52484;
    GameEntity *target = &lbl_802C6280;

    e->valueA4 += speed;
    switch (e->state92) {
    case 0:
        e->value7AC = 0.0f;
        e->angle7B0 = 0.0f;
        e->value7B4 = 16.0f;
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        e->value796 = 0;
        fn_80129E1C(e, 1, 0);
        e->valueA4 = 0.0f;
        e->state92++;
    case 1:
        if (e->alpha277 < 0xF0) e->alpha277 += 8; else e->alpha277 = 0xFF;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &vector);
        e->transform.position.x += vector.x * speed;
        e->transform.position.y += vector.y * speed;
        e->transform.position.z += vector.z * speed;
        if (fn_800E90A4(&e->transform.position, &e->target7B8) < 400.0f) {
            e->alpha277 = 0xFF;
            e->transform.position.y = e->target7B8.y;
            e->transform.position.z = e->target7B8.z;
            fn_80129E1C(e, 0, 0);
            e->state92++;
        }
        if (e->valueA4 >= 180.0f) fn_800FE8C0(e, 3, 0);
        break;
    case 2:
        e->transform.rotation.x += e->value7C4;
        while (e->transform.rotation.x >= PI) e->transform.rotation.x -= TAU;
        while (e->transform.rotation.x <= -PI) e->transform.rotation.x += TAU;
        e->value7C4 += speed * 0.008f;
        if (e->value7C4 > 0.48f) {
            e->value7AC = 0.0f;
            e->angle7B0 = 0.0f;
            e->value7B4 = 10.0f;
            vector.x = target->transform.position.x;
            vector.y = target->transform.position.y + 120.00001f;
            vector.z = fn_80032CF8(e) + e->transform.position.z;
            e->transform.rotation.x = -fn_800E9124(&e->transform.position, &vector);
            e->transform.rotation.y = 0.0f;
            e->transform.rotation.z = 0.0f;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &vector);
        e->transform.position.x += vector.x * speed;
        e->transform.position.y += vector.y * speed;
        e->transform.position.z += vector.z * speed;
        if (e->valueA4 >= 180.0f) fn_800FE8C0(e, 3, 0);
        break;
    }
    if (e->value796 == 0) fn_800DD9A0(e, lbl_8021D940);
    fn_800A5158(e);
}
