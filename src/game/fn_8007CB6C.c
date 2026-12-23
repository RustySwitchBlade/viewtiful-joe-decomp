#include "game.h"

f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
int fn_800E348C(GameEntity *e, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *e);
int fn_800137E0(GameEntity *e, int a);
int fn_800811B0(GameEntity *e, int a);
void fn_800133F8(GameEntity *e, int a);
void fn_800FE808(GameEntity *e, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity *e, int a, int b);
void fn_800FE8D8(GameEntity *e, int a, int b, int c, int d);

/* Turns the entity towards the player and moves it forwards; sets state92 to 1 when dist is small enough. */
void fn_8007CB6C(GameEntity *e, f32 dist) {
    f32 dt = lbl_803381B0->value52484;
    int shift = (e->flags98 & 3) << 2;
    GameEntity *player = &lbl_802C6280;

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
        fn_800E348C(e, 2, shift, 1, 6);
        e->state93++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, dt * 4.0f, e->transform.rotation.y);
        if (fn_800811B0(e, 0) != 0) {
            break;
        }
        if (dist <= e->value1042 * 100.0f + 400.0f) {
            fn_800FE8D8(e, 1, 1, 1, 0);
        }
        break;
    }
}

/* Turns the entity towards the player and moves it forwards at half that speed; sets state92 to 0 when dist gets large
   and to 3 when it gets small. */
void fn_8007CD2C(GameEntity *e, f32 dist) {
    f32 dt = lbl_803381B0->value52484;
    int shift = (e->flags98 & 3) << 2;
    GameEntity *player = &lbl_802C6280;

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
        fn_800E348C(e, 0x5F, shift, 1, 6);
        e->state93++;
    case 1:
        fn_800E36CC(e);
        fn_800FE808(e, dt * 2.0f, e->transform.rotation.y);
        if (fn_800811B0(e, 0) != 0) {
            break;
        }
        if (dist > (e->value1042 * 100.0f + 400.0f) * 1.3f) {
            fn_800FE8D8(e, 1, 1, 0, 0);
        } else if (dist <= e->value1042 * 120.00001f + 370.0f) {
            fn_800FE8D8(e, 1, 1, 3, 0);
        }
        break;
    }
}

/* Turns the entity towards the player and moves it backwards while valueA4 counts down, then picks its next state
   from the player's state, the distance and value1042. */
void fn_8007CF28(GameEntity *e, f32 dist, int flag) {
    f32 dt = lbl_803381B0->value52484;
    int shift = (e->flags98 & 3) << 2;
    GameEntity *player = &lbl_802C6280;

    e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                           e->transform.rotation.y, dt * 0.10471976f * 2.0f);
    while (e->transform.rotation.y >= 3.1415927f) {
        e->transform.rotation.y -= 6.2831855f;
    }
    while (e->transform.rotation.y <= -3.1415927f) {
        e->transform.rotation.y += 6.2831855f;
    }
    switch (e->state93) {
    case 0:
        fn_800E348C(e, 0x60, shift, 5, 3);
        e->valueA4 = 30.0f;
        e->state93++;
    case 1:
        fn_800E36CC(e);
        if (player->kind90 == 1 && player->state91 == 2) {
            fn_800FE8D8(e, 1, 1, 3, 0);
            break;
        }
        fn_800FE808(e, -(dt * 2.0f * 2.0f), e->transform.rotation.y);
        e->valueA4 -= dt;
        if (e->flags174 & 0x20) {
            fn_800FE8C0(e, 1, 4);
            break;
        }
        if (dist > (e->value1042 * 100.0f + 400.0f) * 2.0f) {
            fn_800FE8D8(e, 1, 1, 0, 0);
            break;
        }
        if (dist < 190.0f) {
            if (player->kind90 == 1 && player->state91 == 0x10) {
                fn_800FE8D8(e, 1, 1, 8, 0);
            } else if (fn_800137E0(e, 0) != 0) {
                fn_800FE8D8(e, 1, 1, 7, 0);
            }
            break;
        }
        if (dist >= e->value1042 * 120.00001f + 370.0f) {
            if (flag != 0) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            } else if (e->valueA4 >= 180.0f) {
                fn_800FE8D8(e, 1, 1, 3, 0);
            }
            if (fn_800811B0(e, 0) != 0) {
                fn_800FE8D8(e, 1, 1, 6, 0);
            }
            break;
        }
        if (e->valueA4 < 0.0f && e->value1042 == 0 && flag != 0) {
            fn_800133F8(e, 1);
        }
        break;
    }
}

/* Turns the entity towards the player in place, then picks its next state from the player's state, the distance and
   value1042. */
void fn_8007D264(GameEntity *e, f32 dist) {
    f32 dt = lbl_803381B0->value52484;
    int shift = (e->flags98 & 3) << 2;
    GameEntity *player = &lbl_802C6280;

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
        fn_800E348C(e, 0x5E, shift, 1, 4);
        e->valueA4 = 32.0f;
        e->state93++;
    case 1:
        fn_800E36CC(e);
        if (player->kind90 == 1 && player->state91 == 2) {
            break;
        }
        if (e->flags174 & 0x20) {
            fn_800FE8C0(e, 1, 4);
            break;
        }
        if (dist > e->value1042 * 100.0f + 400.0f + 80.0f) {
            e->valueA4 = fn_800E9F74(e->valueA4 - dt, 2);
            if (e->valueA4 <= 0.0f) {
                fn_800FE8D8(e, 1, 1, 0, 0);
            }
        } else if (dist < 190.0f) {
            if (player->kind90 == 1 && player->state91 == 0x10) {
                fn_800FE8D8(e, 1, 1, 8, 0);
            } else if (fn_800137E0(e, 0) != 0) {
                fn_800FE8D8(e, 1, 1, 7, 0);
            }
        } else if (dist <= e->value1042 * 120.00001f + 370.0f - 60.000004f) {
            if (fn_800137E0(e, 0) != 0) {
                fn_800FE8D8(e, 1, 1, 2, 0);
            }
        }
        if (e->value7C4 <= 0.0f) {
            fn_800133F8(e, 0);
        }
        break;
    }
}
