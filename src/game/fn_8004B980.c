#include "game.h"
#include "game_entity.h"

/* Last constant of fn_8004B770 (read there as an extern); keeps this pool 8-aligned. */
const f32 lbl_801FA020 __attribute__((section(".rodata"))) = 100.0f;

f32 fn_800E9358(GameVec3 *, GameVec3 *, f32, f32);
int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
int fn_8004B3F0(GameEntity *, int);
void fn_8004C82C(GameEntity *);

/* State handler, stepped by state93: turns towards lbl_802C6280 and moves forward, picking the next state from the
   distance passed in. */
void fn_8004B980(GameEntity *e, int mode, f32 distance) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    int sub = (e->flags98 & 3) * 4;
    f32 level;

    e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                           e->transform.rotation.y, dt * 0.10471976f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 1, sub, 1, 6);
        e->valueA4 = 0.0f;
        e->state93++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, dt + dt, e->transform.rotation.y);
        e->valueA4 += dt;
        if (fn_8004B3F0(e, 0) != 0)
            break;
        level = (int)e->value1042;
        if (distance > (level * 110.0f + 340.0f) * 1.3f) {
            fn_800FE8D8(e, 1, 1, 0, 0);
        } else if (distance <= level * 170.0f + 170.0f) {
            if (mode != 0) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            } else if (e->valueA4 >= 180.0f) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            }
        }
        break;
    }
}

/* State handler like fn_8004B980, but passes a negative speed to fn_800FE808. */
void fn_8004BBC4(GameEntity *e, int mode, f32 distance) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    int sub = (e->flags98 & 3) * 4;
    f32 level;

    e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                           e->transform.rotation.y, dt * 0.10471976f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 2, sub, 1, 6);
        e->valueA4 = 30.0f;
        e->state93++;
    case 1:
        fn_800E36CC(e);
        if (player->kind90 == 1 && player->state91 == 2) {
            fn_800FE8D8(e, 1, 1, 3, 0);
            break;
        }
        fn_800FE808(e, -(dt + dt), e->transform.rotation.y);
        if (e->state1041 == 1 && e->value1042 == 0) {
            fn_8004C82C(e);
            break;
        }
        e->valueA4 -= dt;
        level = (int)e->value1042;
        if (distance > (level * 110.0f + 340.0f) * 2.0f) {
            fn_800FE8D8(e, 1, 1, 0, 0);
        } else if (distance >= level * 170.0f + 170.0f) {
            if (mode != 0) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            } else if (e->valueA4 >= 180.0f) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            }
            if (fn_8004B3F0(e, 0) != 0) {
                fn_800FE8D8(e, 1, 1, 6, 0);
            }
        } else if (e->valueA4 < 0.0f && e->value1042 == 0) {
            fn_8004C82C(e);
        }
        break;
    }
}
