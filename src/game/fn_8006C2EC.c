#include "game.h"

#define WRAP(a) while ((a) >= GAME_PI) (a) -= GAME_TAU; while ((a) <= -GAME_PI) (a) += GAME_TAU
/* 0x7C4-0x7CF: the entity moves towards a point 60 above this position */
#define TARGET(e) (*(GameVec3 *)&(e)->value7C4)

f32 cosf(f32);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, const GameVec3 *in, GameVec3 *out);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

extern u8 lbl_80218E0C[];
extern u8 lbl_80218E44[];
extern u8 lbl_80218E7C[];

/* Copies the position of lbl_802C6280 to 0x7C4 (inside one region a fixed y and z replace the copied ones), then
   swings along z, spins about y and steps 4 units per time unit towards a point 60 above that position. valueA4 is the
   time left: state 1 calls fn_800FE970 each time, state 2 is the last 96. */
void fn_8006C2EC(GameEntity *e) {
    GameVec3 v;
    GameVec3 step; /* the rotation first, then the movement */
    GameMatrix m;
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    e->flag7D5 = 1;
    TARGET(e) = player->transform.position;
    if (player->transform.position.z >= -2000.0f && player->transform.position.z <= 4500.0f
        && player->referenceY <= -2400.0f && player->transform.position.y < -1700.0f) {
        e->flag7D5 = 0;
        e->value7C8 = -1400.0f;
        e->value7CC = 2400.0f;
    }
    switch (e->state92) {
    case 0:
        e->value796 = 0;
        e->value797 = 0;
        e->valueA4 = 396.0f;
        e->state92++;
    case 1:
    case 2:
        if (e->valueA4 < 96.0f) {
            e->alpha277 = e->valueA4;
        }
        e->value7AC += dt * 0.02f;
        e->transform.position.z += cosf(e->value7AC) * e->value7B4 * dt;
        e->transform.rotation.y += dt * 0.5f;
        WRAP(e->transform.rotation.y);
        fn_800FE808(e, dt, e->transform.rotation.y);
        v.x = e->value7C4;
        v.y = e->value7C8 + 60.0f;
        v.z = e->value7CC;
        step.x = -fn_800E9124(&e->transform.position, &v) * dt;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = dt * 4.0f;
        step.y = 0.0f;
        step.z = 0.0f;
        fn_800F89C4(m, step);
        PSMTXMultVec(m, &v, &step);
        e->transform.position.x += step.x;
        e->transform.position.y += step.y;
        e->transform.position.z += step.z;
        if (e->state92 == 1) {
            fn_800DD9A0(e, lbl_80218E0C);
            fn_800DD9A0(e, lbl_80218E44);
            fn_800DD9A0(e, lbl_80218E7C);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 180.0f;
            fn_800FE970(player, e, 0, &v, 40.0f, 0x20007000, 10);
        }
        e->valueA4 -= dt;
        if (e->valueA4 <= 0.0f) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->valueA4 < 96.0f) {
            e->state92 = 2;
        } else if (e->state92 == 1 && (e->value796 != 0 || e->value797 != 0)) {
            e->valueA4 = 96.0f;
            e->state92 = 2;
        }
        break;
    }
}
