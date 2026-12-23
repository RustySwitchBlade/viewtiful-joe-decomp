#include "game.h"

int fn_80129E1C(GameEntity *, int, int);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
void fn_800EA58C(GameEntity *, s32, f32 *, s32, f32);
f32 fn_800E9510(const GameTransform *a, const GameTransform *b);
void fn_800FE8C0(GameEntity *, s32, s32);
extern f32 lbl_8033810C;

/* Turns toward the player, stepping the counters of owner1060 and child1064 in opposite directions by the sign of the
 * turn. Within a degree of facing the player it calls fn_800FE8C0. */
void fn_8006261C(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 turn;
    f32 angle;

    if (e->state92 == 0) {
        fn_80129E1C(e, 4, 0);
        e->state92++;
    }
    turn = fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y,
                       lbl_8033810C * 0.06981317f);
    e->transform.rotation.y += turn;
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    if (turn > 0.0f) {
        fn_800EA58C(e->owner1060, 1, &e->owner1060->timerAC, 6, 2.0f);
        fn_800EA58C(e->child1064, 0, &e->child1064->timerAC, 6, 2.0f);
    } else {
        fn_800EA58C(e->owner1060, 0, &e->owner1060->timerAC, 6, 2.0f);
        fn_800EA58C(e->child1064, 1, &e->child1064->timerAC, 6, 2.0f);
    }
    angle = fn_800E9510(&e->transform, &player->transform);
    if (angle > -0.017453292f && angle < 0.017453292f) {
        fn_80129E1C(e, 5, 0);
        fn_800FE8C0(e, 1, 4);
    }
}
