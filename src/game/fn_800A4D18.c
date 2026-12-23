#include "game.h"
#include "game_entity.h"

f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
f32 fn_80033188(const GameVec3 *a, const GameVec3 *b);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_80129E1C(GameEntity *e, s32 a, s32 b);
void fn_800FE8C0(GameEntity *e, s32 a, s32 b);
void fn_800DD9A0(GameEntity *e, void *table);
void fn_800A5158(GameEntity *e);
extern u8 lbl_8021D940[];
extern u8 lbl_8021D978[];

#define PI 3.1415927f
#define TAU 6.2831855f
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_800A4D18(GameEntity *e) {
    GameMatrix m;
    GameVec3 direction;
    f32 speed = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        e->value7AC = 0.0f;
        e->angle7B0 = 0.0f;
        e->value7B4 = 20.0f;
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        e->value796 = 0;
        e->state92++;
    case 1:
        if (e->alpha277 < 0xF0) e->alpha277 += 8; else e->alpha277 = 0xFF;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &direction);
        e->transform.position.x += direction.x * speed;
        e->transform.position.y += direction.y * speed;
        e->transform.position.z += direction.z * speed;
        if (ABS(fn_80033188(&e->transform.position, &e->target7B8)) < 30.0f) {
            e->alpha277 = 0xFF;
            e->transform.position.y = e->target7B8.y;
            e->value7C4 = 0.0f;
            fn_80129E1C(e, 0, 0);
            e->state92++;
        }
        break;
    case 2:
        e->transform.rotation.x += e->value7C4;
        while (e->transform.rotation.x >= PI) e->transform.rotation.x -= TAU;
        while (e->transform.rotation.x <= -PI) e->transform.rotation.x += TAU;
        e->value7C4 += speed * 0.008f;
        if (e->value7C4 > 0.48f) {
            e->value7AC = 0.0f;
            e->angle7B0 = 0.0f;
            e->value7B4 = 12.0f;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        e->transform.rotation.x += e->value7C4 * speed;
        while (e->transform.rotation.x >= PI) e->transform.rotation.x -= TAU;
        while (e->transform.rotation.x <= -PI) e->transform.rotation.x += TAU;
        if (e->transform.rotation.x > 1.5707964f) e->transform.rotation.x = 1.5707964f;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &direction);
        e->transform.position.x += direction.x * speed;
        e->transform.position.y += direction.y * speed;
        e->transform.position.z += direction.z * speed;
        e->valueA4 += speed;
        if (e->valueA4 >= 180.0f) fn_800FE8C0(e, 3, 0);
        if (e->transform.position.y < e->referenceY) fn_800FE8C0(e, 3, 0);
        break;
    }
    if (e->value796 == 0) {
        fn_800DD9A0(e, lbl_8021D940);
        fn_800DD9A0(e, lbl_8021D978);
    }
    fn_800A5158(e);
}
