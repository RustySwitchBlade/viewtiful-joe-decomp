#include "game.h"

typedef f32 Mtx34[3][4];

GameEntity *fn_800A1D10(GameEntity *entity);
GameEntity *fn_8019D610(u32 id, int a);
f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void PSMTXMultVec(Mtx34 m, GameVec3 *in, GameVec3 *out);
void fn_800FE8C0(GameEntity *entity, int a, int b);
struct HitRecord *fn_800FE970(GameEntity *target, GameEntity *entity, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power);

extern GameEntity lbl_802C6280;

/*
 * A two-step state handler (state92). Step 0 sets rotation.x from the angle to target7B8. Step 1 puts target7B8 on
 * the entity from fn_800A1D10 (its position plus that of its part 0), or 100 above the player when there is none,
 * turns towards it and moves along the rotated vector at 0x7AC until valueA4 reaches 120 or state2C0 is set.
 */
void fn_80089408(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameEntity *linked = fn_800A1D10(e);
    GameEntity *part;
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
        e->valueA4 = 0.0f;
        e->value796 = 0;
        e->state92++;
    case 1:
        if (linked != NULL) {
            part = fn_8019D610(linked->value84, 0);
            e->target7B8.x = linked->transform.position.x + part->transform.position.x;
            e->target7B8.y = linked->transform.position.y + part->transform.position.y;
            e->target7B8.z = linked->transform.position.z + part->transform.position.z;
        } else {
            e->target7B8.x = player->transform.position.x;
            e->target7B8.y = player->transform.position.y + 100.0f;
            e->target7B8.z = player->transform.position.z;
        }
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &e->target7B8);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        fn_800F89C4(m, e->transform.rotation);
        PSMTXMultVec(m, (GameVec3 *)&e->value7AC, &step);
        e->transform.position.x += step.x * dt;
        e->transform.position.y += step.y * dt;
        e->transform.position.z += step.z * dt;
        e->valueA4 += dt;
        if (e->valueA4 >= 120.0f || e->state2C0 != 0) {
            fn_800FE8C0(e, 3, 0);
        } else {
            fn_800FE970(player, e, 0, NULL, 20.0f, 0x22000, 0x14);
        }
        break;
    }
}
