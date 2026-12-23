#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

f32 sinf(f32);

u32 fn_8019D630(void);
f32 fn_800E9124(GameVec3 *, GameVec3 *);
void fn_800F89C4(GameVec3 *, GameVec3 *);
void PSMTXMultVec(GameVec3 *, GameVec3 *, GameVec3 *);
int fn_800E348C(GameEntity *, int, int, int, int);
GameEntity *fn_8019D610(u32, int);
GameWorldObject *fn_800C503C(s32, s32, u32, s32);
int fn_80129E1C(GameEntity *, int, int);
int fn_800E36CC(GameEntity *);
int fn_80045684(GameEntity *);
void fn_80045480(GameEntity *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
f32 fn_800E93E8(f32, f32, f32);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

/* Turns to face the player and bobs in place; calls fn_800FE8C0 when it is within 270 units of the
   sum of the player's position and the vector at 0x60 of the object fn_8019D610(player->value84, 1)
   returns, or when valueA4 passes 60. */
void fn_80041EE0(GameEntity *e) {
    GameVec3 target;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *anchor;

    e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, step * 0.10471976f);
    WRAP(e->transform.rotation.y);
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x58, 0, 1, 3);
        e->valueA4 = 0.0f;
        e->angle7B0 = 0.0f;
        e->state7E7 = 1;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->angle7B0 += step * 0.4f;
        WRAP(e->angle7B0);
        e->transform.position.y += sinf(e->angle7B0) * 1.1f;
        e->valueA4 += step;
        anchor = fn_8019D610(player->value84, 1);
        target.x = anchor->transform.position.x + player->transform.position.x;
        target.y = anchor->transform.position.y + player->transform.position.y;
        target.z = anchor->transform.position.z + player->transform.position.z;
        if (fn_800E90A4(&e->transform.position, &target) <= 72900.0f) {
            if (e->state1041 == 1) {
                if (e->state95 & 1) {
                    fn_800FE8C0(e, 1, 3);
                } else {
                    fn_800FE8C0(e, 1, 2);
                }
                e->value7D7 = (fn_8019D630() & 1) + 1;
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        }
        if (e->valueA4 > 60.0f) {
            fn_800FE8C0(e, 1, 1);
        }
        fn_80045684(e);
        break;
    }
}

/* Where the hopper aims first: eight (y, z) offsets from the player. */
static const f32 waypoints[8][2] = {
    {290.0f, -200.0f}, {290.0f, 200.0f}, {240.0f, -200.0f}, {240.0f, 200.0f},
    {190.0f, -250.0f}, {190.0f, 250.0f}, {190.0f, 200.0f},  {190.0f, -200.0f},
};

/* Attach the exhaust effect `fx` to the hopper, aimed from its anchor, offset by dx. */
#define EXHAUST(fx, dx)                                                           \
    fx->flagsD0 |= 0x2000;                                                        \
    fx->vector74.x = (e->transform.rotation.x - anchor->transform.rotation.x) + PI / 2; \
    fx->vector74.y = e->transform.rotation.y - anchor->transform.rotation.y;      \
    fx->vector74.z = e->transform.rotation.z - anchor->transform.rotation.z;      \
    WRAP(fx->vector74.x);                                                         \
    WRAP(fx->vector74.y);                                                         \
    WRAP(fx->vector74.z);                                                         \
    fx->valueD4 = -1; \
    fx->position.x += dx; \
    fx->position.y += -24.0f; \
    fx->position.z += -20.2f;

/* Hopper enemy state machine: picks a spot near the player, leaps at it, turns to face the
   player, then bobs in place and either leaps again or leaves. */
void fn_800421B0(GameEntity *e) {
    GameVec3 target;
    GameVec3 out;
    GameVec3 dir;
    GameVec3 unused1; /* two vectors the original declares and never uses */
    GameVec3 unused2;
    GameVec3 rot;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *anchor;
    GameWorldObject *fx;
    u32 i;
    s32 dzi;

    switch (e->state92) {
    case 0:
        i = fn_8019D630() & 7;
        target.x = 0.0f;
        target.y = player->transform.position.y + waypoints[i][0];
        target.z = player->transform.position.z + waypoints[i][1];
        e->value7AC = 0.0f;
        e->angle7B0 = 0.0f;
        e->value7B4 = 10.0f;
        e->target7B8.x = -fn_800E9124(&e->transform.position, &target);
        e->target7B8.y = 0.0f;
        e->target7B8.z = 0.0f;
        rot = e->target7B8;
        fn_800F89C4(&dir, &rot);
        PSMTXMultVec(&dir, (GameVec3 *)&e->value7AC, &out);
        if (e->transform.rotation.y > PI / 2) {
            if (out.z > 0.0f) {
                fn_800E348C(e, 0x5A, 0, 1, 3);
            } else {
                fn_800E348C(e, 0x59, 0, 1, 3);
            }
        } else {
            if (out.z < 0.0f) {
                fn_800E348C(e, 0x5A, 0, 1, 3);
            } else {
                fn_800E348C(e, 0x59, 0, 1, 3);
            }
        }
        e->valueA4 = (f32)((e->flags98 & 7) * 10) + 40.0f;
        e->timerAC = 1000.0f;
        if (player->transform.position.z > e->transform.position.z) {
            e->angle2EC = 0.0f;
        } else {
            e->angle2EC = PI;
        }
        if (e->state95 <= 1) {
            anchor = fn_8019D610(e->value84, 1);
            if (e->objectFEC == NULL) {
                fx = fn_800C503C(0x823D, 0, e->value84, 1);
                e->objectFEC = fx;
                if (fx != NULL) {
                    EXHAUST(fx, -6.8f)
                }
            }
            if (e->objectFF0 == NULL) {
                fx = fn_800C503C(0x823D, 0, e->value84, 1);
                e->objectFF0 = fx;
                if (fx != NULL) {
                    EXHAUST(fx, 6.8f)
                }
            }
            if (fn_8019D630() & 1) {
                fn_80129E1C(e, 0x29, 0);
            } else {
                fn_80129E1C(e, 0x2A, 0);
            }
        } else {
            if (fn_8019D630() & 1) {
                fn_80129E1C(e, 0x31, 0);
            } else {
                fn_80129E1C(e, 0x32, 0);
            }
        }
        e->state7E7 = 1;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        if (fn_80045684(e) != 0) {
            break;
        }
        fn_80045480(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.10471976f);
        WRAP(e->transform.rotation.y);
        rot = e->target7B8;
        fn_800F89C4(&dir, &rot);
        PSMTXMultVec(&dir, (GameVec3 *)&e->value7AC, &out);
        e->transform.position.x += out.x * step;
        e->transform.position.y += out.y * step;
        e->transform.position.z += out.z * step;
        e->value7B4 -= step * 0.15f;
        if (e->value7B4 < 0.0f) {
            e->value7B4 = 0.0f;
        }
        dzi = (s32)(e->transform.position.z - player->transform.position.z);
        dzi = dzi < 0 ? -dzi : dzi;
        if ((f32)dzi >= 280.0f) {
            if (e->transform.position.z <= player->transform.position.z) {
                if (e->target7B8.x > -PI / 2 && e->target7B8.x < PI / 2 && e->transform.rotation.y <= PI / 2) {
                    e->transform.position.z += step * 10.0f;
                }
            } else {
                if ((e->target7B8.x < -PI / 2 || e->target7B8.x > PI / 2) && (e->target7B8.x >= PI / 2 || e->target7B8.x <= -PI / 2) &&
                    e->transform.rotation.y >= PI / 2) {
                    e->transform.position.z -= step * 10.0f;
                }
            }
        }
        if (e->transform.position.y <= e->referenceY) {
            if (e->target7B8.x > -PI / 2 && e->target7B8.x < PI / 2) {
                e->target7B8.x -= PI / 2;
            } else {
                e->target7B8.x += PI / 2;
            }
            WRAP(e->target7B8.x);
        }
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f || e->value7B4 <= 0.0f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 0x58, 0, 1, 8);
        if (e->state95 <= 1) {
            fn_80129E1C(e, 0x2B, 0);
        }
        e->angle7B0 += (f32)(s32)e->flags98 * 0.04f;
        e->valueA4 = 0.0f;
        e->state92++;
    case 3:
        fn_800E36CC(e);
        if (fn_80045684(e) != 0) {
            break;
        }
        e->angle7B0 += step * 0.1f;
        WRAP(e->angle7B0);
        e->transform.position.y += sinf(e->angle7B0) * 1.1f;
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, step * 0.10471976f);
        WRAP(e->transform.rotation.y);
        if (e->valueA4++ > 60.0f) {
            if (--e->value7D7 == 0 || e->state1041 == 1) {
                if (e->state95 & 1) {
                    fn_800FE8C0(e, 1, 3);
                } else {
                    fn_800FE8C0(e, 1, 2);
                }
                e->value7D7 = (fn_8019D630() & 1) + 1;
            } else {
                e->state92 = 0;
            }
        }
        break;
    }
}
