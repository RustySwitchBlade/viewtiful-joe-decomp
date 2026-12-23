/* An entity state that turns toward the player (fn_8000D71C) and a test of the player's distance
   and facing (fn_8000DD44). They share this file: their constants run back to back
   (0x801F7184..0x801F71D8). */
#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

#define GAME lbl_803381B0
#define PLAYER ((GameEntity *)&lbl_802C6280)

#define IS_BIG(e) ((e)->state94 == 8 || (e)->state94 == 0x81)

/* The last constant of fn_8000D55C's pool, which that function loads by name. It is defined
   here because this file's pool starts with it, 8-aligned. */
const f32 lbl_801F7180 __attribute__((section(".rodata"))) = 120.0f;

int abs(int);
int fn_800E36CC(GameEntity *);
void fn_800FE8C0(GameEntity *, int, int);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_80018CF0(GameEntity *, int, int);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_800133F8(GameEntity *, int);
f32 fn_8019D6A4(void);
int fn_80129E1C(GameEntity *, int, int);
int fn_800137E0(GameEntity *, int);
int fn_80013800(GameEntity *, int);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
int fn_800E95A8(GameEntity *, GameEntity *);

/* Starts the animation for the entity's type (0, 1), then turns it toward the player and picks
   the next action by the distance between the two (2). */
void fn_8000D71C(GameEntity *e) {
    GameEntity *p = PLAYER;
    f32 step = GAME->value52484;
    int start = (e->flags98 & 7) * 9;
    int blend = (e->flags98 & 3) + 7;
    int level = 1;
    int dist;

    if ((s32)GAME->flagsAAC < 0) {
        if (e->transform.position.y < p->value28D0 + 50.0f &&
            e->transform.position.y > p->value28D0 - 50.0f && e->value1043 == p->value28E5 &&
            e->value1042 < p->value28E4) {
            fn_800E36CC(e);
            fn_800FE8C0(e, 1, 5);
            return;
        }
    }

    switch (e->state92) {
    case 0:
        e->valueA4 = e->flags98 * 10;
        if (e->valueA4 > 80.0f) {
            e->valueA4 -= 80.0f;
        }
        e->valueA4 += 24.0f;
    case 1:
        if (IS_BIG(e)) {
            fn_800E348C(e, 0x44, start, 1, blend);
            e->valueA4 *= 0.5f;
        } else if (e->state94 == 0x4C) {
            fn_800E348C(e, 0x5E, start, 1, blend);
        } else if (e->state94 == 0xF) {
            fn_800E348C(e, 8, start, 1, blend);
        } else if (e->state94 == 0 || e->state94 == 0xC2 || e->state94 == 0xC3) {
            if (e->state95 == 2) {
                fn_800E348C(e, 0x74, start, 1, blend);
                fn_80018CF0(e, 1, 1);
            } else {
                fn_800E348C(e, 0, start, 1, blend);
            }
        } else {
            fn_800E348C(e, 0, start, 1, blend);
        }
        e->state92 = 2;
    case 2:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &p->transform.position,
                                               e->transform.rotation.y, step * 0.10471976f);
        WRAP(e->transform.rotation.y);
        if (p->transform.position.y - 101.0f > e->transform.position.y) {
            level = 0;
        }
        if (p->transform.position.y + 101.0f < e->transform.position.y) {
            level = 0;
        }
        dist = e->transform.position.z - p->transform.position.z;
        dist = abs(dist);
        e->valueA4 -= step;
        if (e->value1042 == 0 && dist > e->scale80 * 120.00001f) {
            if (e->state94 == 0x14) {
                fn_800FE8D8(e, 1, 1, 1, 0);
            } else {
                fn_800FE8D8(e, 1, 1, 5, 0);
            }
            break;
        }
        if (e->count7D4 == 0 && IS_BIG(e)) {
            fn_800FE8D8(e, 1, 0xC, 2, 0);
            break;
        }
        if (e->state1041 == 1 && e->value1042 == 0 && level) {
            fn_800133F8(e, 1);
            break;
        }
        if (dist >= e->value1042 * 110.0f + 240.00002f + 30.000002f) {
            e->valueA8 -= step;
            if (e->valueA8 <= 0.0f) {
                e->valueA8 = fn_8019D6A4() * 200.0f + (e->flags98 & 7) * 60;
                fn_80129E1C(e, 9, 0);
            }
            if (level) {
                fn_800FE8D8(e, 1, 1, 1, 0);
            }
            break;
        }
        if (fn_800137E0(e, 0) &&
            dist < e->scale80 * 120.00001f + e->value1042 * 120.00001f - 30.000002f) {
            fn_800FE8D8(e, 1, 1, 2, 0);
            break;
        }
        if (e->value1042 == 2) {
            if (e->value1043 == 0) {
                if (p->value2936 == 0) {
                    fn_800FE8C0(e, 1, 0x17);
                }
            } else {
                if (p->value2937 == 0) {
                    fn_800FE8C0(e, 1, 0x17);
                }
            }
        }
        if (fn_80013800(e, 0) == 0 && e->value1042 == 0 && e->valueA4 <= 30.0f) {
            fn_800133F8(e, 1);
        }
        break;
    }
}

/* 1 if fn_800E95A8 holds for `e` and the player, their fn_800E90A4 value is within reach (1.6
   times as much for types 8 and 0x81) and their y rotations lie on opposite sides of PI / 2. */
int fn_8000DD44(GameEntity *e) {
    GameEntity *p = PLAYER;
    f32 dist;
    f32 reach;

    if (fn_800E95A8(e, p)) {
        dist = fn_800E90A4(&e->transform.position, &p->transform.position);
        reach = 32400.0f;
        if (IS_BIG(e)) {
            reach *= 1.6f;
        }
        if (dist <= reach) {
            if (p->transform.rotation.y < PI / 2) {
                if (e->transform.rotation.y > PI / 2) {
                    return 1;
                }
            } else {
                if (e->transform.rotation.y < PI / 2) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
