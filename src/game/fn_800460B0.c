#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

u32 fn_8019D630(void);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
f32 fn_800E93E8(f32, f32, f32);
int fn_800E36CC(void *);
int fn_800E95A8(const GameTransform *, const GameTransform *);
void fn_800FE8C0(GameEntity *, int, int);

/*
 * Per-frame handler that steps through state92: turns toward angle2EC (0 or PI, by which side on z lbl_802C6280 is),
 * then goes back to state 0 once fn_800E95A8 returns 0, or calls fn_800FE8C0 once state93 has counted to 3.
 */
void fn_800460B0(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    f32 turn;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, 0, 5, 3);
        if (fn_8019D630() & 1) {
            fn_80129E1C(e, 9, 0);
        }
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        e->state92++;
    case 1:
        fn_800E36CC(e);
        turn = fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.10471976f);
        e->transform.rotation.y += turn;
        while (e->transform.rotation.y >= PI) {
            e->transform.rotation.y -= TAU;
        }
        while (e->transform.rotation.y <= -PI) {
            e->transform.rotation.y += TAU;
        }
        if (turn == 0.0f) {
            e->state92 = 2;
        }
        break;
    case 2:
        fn_800E348C(e, 0, 0, 1, 6);
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            e->state93++;
            if (e->state93 > 2) {
                fn_800FE8C0(e, 1, 1);
            }
        } else if (fn_800E95A8(&e->transform, &player->transform) == 0) {
            e->state92 = 0;
        }
        break;
    }
}
