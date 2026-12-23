#include "game.h"

typedef f32 Mtx34[3][4];

f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);
void fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800FE8C0(GameEntity *entity, int a, int b);

extern GameEntity lbl_802C6280;
extern u8 lbl_8021BADC[];
extern u8 lbl_8021BB14[];

/* Keeps an angle between -pi and pi. */
#define WRAP_ANGLE(angle)                \
    while ((angle) >= 3.1415927f) {      \
        (angle) -= 6.2831855f;           \
    }                                    \
    while ((angle) <= -3.1415927f) {     \
        (angle) += 6.2831855f;           \
    }

/*
 * A four-step state handler (state92). Step 0 sets rotation.x from the angle to target7B8, step 1 moves
 * along the rotated vector at 0x7AC until the squared distance to target7B8 is below 400, step 2 turns on x
 * at a growing rate and then sets rotation.x from the angle to a point 120 above the player's position, and
 * step 3 moves along the rotated vector until fn_800FE8C0 sets kind90 to 3 and state91 to 0.
 */
void fn_8008908C(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    Mtx34 m;
    GameVec3 step;

    switch (e->state92) {
    case 0:
        e->value7AC = 0.0f;
        e->angle7B0 = 0.0f;
        e->value7B4 = 16.0f;
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        e->value796 = 0;
        e->state92++;
    case 1:
        if (e->alpha277 < 0xF0) {
            e->alpha277 += 2;
        } else {
            e->alpha277 = 0xFF;
        }
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &step);
        e->transform.position.x += step.x * dt;
        e->transform.position.y += step.y * dt;
        e->transform.position.z += step.z * dt;
        if (fn_800E90A4(&e->transform.position, &e->target7B8) < 400.0f) {
            e->alpha277 = 0xFF;
            e->transform.position.y = e->target7B8.y;
            e->transform.position.z = e->target7B8.z;
            e->state92++;
        }
        break;
    case 2:
        e->transform.rotation.x += e->value7C4;
        WRAP_ANGLE(e->transform.rotation.x);
        e->value7C4 += dt * 0.008f;
        if (e->value7C4 > 0.48f) {
            e->value7AC = 0.0f;
            e->angle7B0 = 0.0f;
            e->value7B4 = 10.0f;
            step.x = player->transform.position.x;
            step.y = player->transform.position.y + 120.00001f;
            step.z = player->transform.position.z;
            e->transform.rotation.x = -fn_800E9124(&e->transform.position, &step);
            e->transform.rotation.y = 0.0f;
            e->transform.rotation.z = 0.0f;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &step);
        e->transform.position.x += step.x * dt;
        e->transform.position.y += step.y * dt;
        e->transform.position.z += step.z * dt;
        e->valueA4 += dt;
        if (e->valueA4 >= 120.0f) {
            fn_800FE8C0(e, 3, 0);
        }
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_8021BADC);
            fn_800DD9A0(e, lbl_8021BB14);
        } else {
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
}
