#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f
#define WRAP(a) while ((a) >= PI) (a) -= TAU; while ((a) <= -PI) (a) += TAU
#define ABS(a) ((a) < 0.0f ? -(a) : (a))

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_800DD9A0(GameEntity *, void *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_80129E1C(GameEntity *, int, int);
extern u8 lbl_80217810[];

/* Steps by state92: turns toward the player until valueA4 has run down from 120, then sets the yaw to 0 or PI and
   moves in y by angle7B0 and forward by value7B4 */
void fn_80054530(GameEntity *e) {
    GameVec3 screen;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 1, 0, 5, 2);
        e->valueA4 = 120.0f;
        fn_80129E1C(e, 0, 0);
        e->value797 = 0;
        e->state92++;
    case 1:
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                               e->transform.rotation.y, step * 0.13962634f);
        WRAP(e->transform.rotation.y);
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            e->state92++;
        } else {
            fn_8019D768(e->vector19C, &screen);
            if (screen.x > 512.0f || screen.x < 0.0f || screen.y > 448.0f || screen.y < 0.0f) {
                fn_800FE8D8(e, 1, 1, 0, 3);
            }
        }
        break;
    case 2:
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = PI;
        }
        e->angle7B0 = (player->transform.position.y - e->transform.position.y) / 24.0f;
        if (ABS(e->angle7B0) < 4.0f) {
            e->angle7B0 *= 2.0f;
        }
        e->value7B4 = (player->transform.position.z - e->transform.position.z) / 24.0f;
        e->value7B4 = ABS(e->value7B4);
        if (e->value7B4 < 3.0f) {
            e->value7B4 = 3.0f;
        }
        e->value796 = 0;
        e->valueA8 = 0.0f;
        if (e->angle7B0 <= 0.0f) {
            fn_800E348C(e, 3, 0, 0, 2);
        }
        e->flags7A8 |= 0x40;
        e->state92++;
    case 3:
        if (e->value796 != 0 && e->value797 == 0) {
            fn_800FE8C0(e, 1, 5);
        } else if (e->state92 == 4) {
            e->angle7B0 = 0.0f;
        } else {
            e->transform.position.y += e->angle7B0 * step;
            fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
            e->valueA8 += step;
            if (e->valueA8 >= 40.0f) {
                e->state92 = 4;
            }
            if (player->transform.position.y + 60.0f > e->transform.position.y) {
                e->state92 = 4;
            }
            if (ABS(e->angle7B0) < 1.0f) {
                e->state92 = 4;
            }
            if (e->value7B4 < 4.0f && ABS(e->angle7B0) < 2.0f) {
                e->state92 = 4;
            }
            fn_800DD9A0(e, lbl_80217810);
        }
        break;
    case 4:
        if (e->value796 != 0 && e->value797 == 0) {
            fn_800FE8C0(e, 1, 5);
        } else if (e->target7B8.y < e->transform.position.y) {
            fn_800E348C(e, 1, e->flags98, 1, 10);
            e->state92++;
        } else {
            e->transform.position.y += e->angle7B0 * step;
            e->angle7B0 += ((e->flags98 & 1) + 2) * step;
            if (e->angle7B0 >= 24.0f) {
                e->angle7B0 = 24.0f;
            }
            e->value7B4 = (e->flags98 & 3) + 8.0f;
            fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
            e->target7B8.y = player->transform.position.y + 314.99997f;
            fn_800DD9A0(e, lbl_80217810);
        }
        break;
    case 5:
        e->angle7B0 -= step * 2.0f;
        e->transform.position.y += e->angle7B0 * step;
        if (e->angle7B0 <= 4.0f) {
            e->state92++;
        }
        break;
    case 6:
        e->angle7B0 -= step * 2.0f;
        e->transform.position.y += e->angle7B0 * step;
        if (e->angle7B0 <= 0.0f) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
    fn_800E36CC(e);
    if ((lbl_803381B0->flagsAAC & 0x40000000) && e->state95 == 1) {
        fn_800FE8C0(e, 1, 3);
    }
}
