/* Flyer enemy state machine: circles up, dives toward the player, lands and leaves. */
#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

/* The position at 0x25C as one vector; game_entity.h has its three values apart. */
typedef struct {
    u8 pad0[0x25C];
    GameVec3 vector25C;
} FlyerWords;
#define FW(e) ((FlyerWords *)(e))

f32 sinf(f32);
f32 cosf(f32);

int fn_800E36CC(GameEntity *);
void fn_800EA618(void *, GameEntity *, int);
void fn_80045480(GameEntity *);
void fn_800A26D0(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
f32 fn_800E93E8(f32, f32, f32);
f32 fn_800E9124(GameVec3 *, GameVec3 *);
f32 fn_800E90A4(GameVec3 *, GameVec3 *);
void fn_800F89C4(GameVec3 *, GameVec3 *);
void PSMTXMultVec(GameVec3 *, GameVec3 *, GameVec3 *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
GameEntity *fn_8019D610(u32, int);

int fn_800E348C(GameEntity *, int, int, int, int);
GameEntity *fn_8009F4E8(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

void fn_80042E64(GameEntity *e) {
    GameVec3 target;
    GameVec3 move;
    GameVec3 goal;
    GameVec3 dir;
    GameVec3 unused1; /* two vectors the original declares and never uses */
    GameVec3 unused2;
    GameVec3 rot;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *o;
    GameEntity *anchor;
    f32 limit;
    f32 d;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x5B, 0, 0, 3);
        e->angle7B0 += (f32)(s32)e->flags98 * 0.04f;
        e->state7E7 = 1;
        e->flags8C |= 0x2000000;
        e->state92++;
    case 1:
        if (fn_800E36CC(e) != 0) {
            o = fn_8009F4E8(-1, 0x2B707, 0x55, 0, 0xFF, 2, 0.0f, 0.0f, 35.0f, 0.0f, e->value831, e->group794);
            if (o != NULL) {
                o->transform.rotation.x = -PI / 2;
                o->referenceY = e->referenceY;
                fn_800EA618(&o->unk250, e, -1);
            }
            e->state92++;
        }
        e->angle7B0 += step * 0.1f;
        WRAP(e->angle7B0);
        e->transform.position.y += sinf(e->angle7B0) * 1.1f * step;
        break;
    case 2:
        fn_800E348C(e, 0x59, 0, 1, 3);
        e->flags7A8 &= ~1;
        e->value7AC = -PI;
        if (e->transform.rotation.y > PI / 2) {
            e->value7D6 = 1;
            e->transform.rotation.y += PI / 4;
        } else {
            e->value7D6 = 0;
            e->transform.rotation.y -= PI / 4;
        }
        WRAP(e->transform.rotation.y);
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        e->state92++;
    case 3:
        fn_80045480(e);
        fn_800E36CC(e);
        if (e->value7D6 != 0) {
            e->value7AC += step * 0.05f;
        } else {
            e->value7AC -= step * 0.05f;
        }
        WRAP(e->value7AC);
        e->transform.position.x += cosf(e->value7AC) * 20.0f * step;
        e->transform.position.z += sinf(e->value7AC) * 27.0f * step;
        if (e->transform.position.y < player->referenceY + 500.0f) {
            e->transform.position.y += 8.0f;
            if (e->transform.position.y > player->referenceY + 500.0f) {
                e->transform.position.y = player->referenceY + 500.0f;
            }
        } else if (e->transform.position.y > player->referenceY + 500.0f) {
            e->transform.position.y -= 8.0f;
            if (e->transform.position.y < player->referenceY + 500.0f) {
                e->transform.position.y = player->referenceY + 500.0f;
            }
        }
        if (e->value7AC > -PI / 4) {
            e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, step * 0.20943952f);
            WRAP(e->transform.rotation.y);
        }
        if (e->transform.position.x >= 0.0f) {
            e->transform.position.x = 0.0f;
            e->flags7A8 |= 1;
            if (player->transform.position.z > e->transform.position.z) {
                e->angle2EC = 0.0f;
            } else {
                e->angle2EC = PI;
            }
            e->valueA4 = 30.0f;
            e->angle7B0 = 0.0f;
            e->value7B4 = 12.0f;
            e->state92++;
        }
        break;
    case 4:
    case 5:
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.10471976f);
        WRAP(e->transform.rotation.y);
        fn_800E36CC(e);
        target.x = player->transform.position.x;
        target.y = player->transform.position.y + 150.0f;
        target.z = player->transform.position.z;
        move.x = -fn_800E9124(&e->transform.position, &target) * step;
        target.x = 0.0f;
        target.y = 0.0f;
        move.y = 0.0f;
        move.z = 0.0f;
        target.z = step + step;
        rot = move;
        fn_800F89C4(&dir, &rot);
        PSMTXMultVec(&dir, &target, &move);
        e->transform.position.y += move.y;
        if (e->flags174 & 0x20) {
            e->transform.position.y += 10.0f;
        }
        if (e->transform.position.y >= e->limit2E0) {
            fn_800FE808(e, e->value7B4 * step * 2.0f, e->transform.rotation.y);
        } else {
            fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        }
        fn_80045480(e);
        if (e->state92 > 4) {
            e->valueA4 += step;
            if ((u32)e->valueA4 > 18) {
                e->valueA4 = 0.0f;
                if (e->state93 > 4) {
                    if (e->state1041 == 1) {
                        fn_800A26D0(e);
                    }
                    e->countFB4 = 0;
                    e->angle7B0 = 2.0f;
                    e->state92++;
                }
                if (e->state93 > 1) {
                    o = fn_8009F3C4(-1, 0x6B707, 0x55, 0, 0xFF, 2, e->transform.rotation.y, e->transform.position.x,
                                    e->transform.position.y + 35.0f, e->transform.position.z, e->value831, e->group794);
                    if (o != NULL) {
                        o->transform.rotation.x = -PI / 2;
                        FW(e)->vector25C = e->transform.position;
                        o->value78 = 0.3f;
                        o->value7C = 0.3f;
                        o->scale80 = 0.3f;
                        o->referenceY = e->referenceY;
                        o->speed7F0 = 3.0f;
                        fn_800FE8C0(o, 1, 1);
                    }
                }
                e->state93++;
            }
        } else {
            d = player->transform.position.z - e->transform.position.z;
            if (d < 0.0f) {
                d = -d;
            }
            if (d < 800.0f) {
                e->state92++;
            }
        }
        break;
    case 6:
        fn_800E36CC(e);
        e->transform.position.y += e->angle7B0;
        e->angle7B0 += step * 1.8f;
        if (e->angle7B0 > 15.0f) {
            e->angle7B0 = 15.0f;
        }
        fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        e->value7B4 += step;
        if (e->value7B4 > 8.0f) {
            e->value7B4 = 8.0f;
        }
        anchor = fn_8019D610(player->value84, 1);
        goal.x = anchor->transform.position.x + player->transform.position.x;
        goal.y = anchor->transform.position.y + player->transform.position.y;
        goal.z = anchor->transform.position.z + player->transform.position.z;
        if (fn_800E90A4(&e->transform.position, &goal) >= 202500.0f) {
            e->state92++;
        }
        break;
    case 7:
        fn_800E36CC(e);
        e->transform.position.y += e->angle7B0;
        e->angle7B0 -= step * 0.5f;
        if (e->angle7B0 < 0.0f) {
            e->angle7B0 = 0.0f;
        }
        fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        e->value7B4 -= step * 0.3f;
        if (e->value7B4 < 0.0f) {
            e->value7B4 = 0.0f;
        }
        e->flags8C &= ~0x2000000;
        if (e->angle7B0 <= 0.0f && e->value7B4 <= 0.0f) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}
