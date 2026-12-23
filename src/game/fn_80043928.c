/* Entity state machine: descends while turning to the player, spawns one object, bobs in place, then climbs until x reaches 0. */
#include "game.h"

#define PI 3.1415927f
#define TAU 6.2831855f

/* value25C, value260 and value264 of game_entity.h as one vector. */
typedef struct {
    u8 pad0[0x25C];
    GameVec3 vector25C;
} FlyerWords;
#define FW(e) ((FlyerWords *)(e))

f32 sinf(f32);
f32 cosf(f32);

int fn_800E36CC(GameEntity *);
void fn_80045480(GameEntity *);
void fn_800A26D0(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
u32 fn_8019D630(void);
int fn_80129E1C(GameEntity *, int, int);
int fn_800E348C(GameEntity *, int, int, int, int);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u8, u8);

#define WRAP(a)                 \
    while ((a) >= PI) {         \
        (a) -= TAU;             \
    }                           \
    while ((a) <= -PI) {        \
        (a) += TAU;             \
    }

void fn_80043928(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity *o;
    f32 turn;

    switch (e->state92) {
    case 0:
        if (e->state95 <= 1) {
            fn_80129E1C(e, 0x2C, 0);
        } else {
            fn_80129E1C(e, 0x33, 0);
        }
        fn_800E348C(e, 0x5A, 0, 0, 3);
        e->flags7A8 &= ~1;
        e->valueA4 = 0.0f;
        e->value7AC = 1.0f;
        e->angle7B0 = 0.0f;
        e->state7E7 = 1;
        e->state92++;
    case 1:
        fn_80045480(e);
        e->transform.position.x -= e->value7AC * step;
        e->value7AC += step * 1.5f;
        if (e->value7AC >= 10.0f) {
            e->value7AC = 10.0f;
        }
        if (e->transform.position.x <= -300.0f) {
            e->state92 = 2;
        }
        e->transform.position.y -= step * 6.0f;
        e->transform.position.y -= cosf(e->angle7B0) * 5.0f * step;
        e->angle7B0 += step * 0.15f;
        turn = fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, step * 0.10471976f);
        e->transform.rotation.y += turn;
        WRAP(e->transform.rotation.y);
        if (fn_800E36CC(e) != 0 && turn == 0.0f) {
            e->state92 = 2;
        }
        e->valueA4 += step;
        if (e->valueA4 > 900.0f) {
            e->state92 = 2;
        }
        break;
    case 2:
        fn_800E348C(e, 0x5B, 0, 0, 4);
        e->state92++;
    case 3:
        if (fn_800E36CC(e) != 0) {
            o = fn_8009F3C4(-1, 0x96B007, 0x54, 0, 0xFF, 0x202, e->transform.rotation.y - PI / 6, e->transform.position.x,
                            e->transform.position.y + 30.000002f, e->transform.position.z, e->value831, e->group794);
            if (o != NULL) {
                o->flags7A8 &= ~1;
                FW(e)->vector25C = e->transform.position;
                o->value78 = 0.3f;
                o->value7C = 0.3f;
                o->scale80 = 0.3f;
                o->referenceY = e->referenceY;
            }
            e->valueA4 = 80.0f;
            e->angle7B0 = 0.19999999f;
            e->state92++;
        }
        break;
    case 4:
        e->angle7B0 += step * 0.1f;
        WRAP(e->angle7B0);
        e->transform.position.y += sinf(e->angle7B0) * 0.9f * step;
        fn_800E36CC(e);
        e->valueA4 -= step;
        if (e->valueA4 <= 0.0f) {
            e->state92++;
        }
        break;
    case 5:
        fn_800E348C(e, 0x59, 0, 0, 3);
        e->angle7B0 = 0.0f;
        e->value7B4 = 0.0f;
        if (e->state95 <= 1) {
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
        if (e->state1041 == 1) {
            fn_800A26D0(e);
        }
        e->countFB4 = 0;
        e->state92++;
    case 6:
        fn_80045480(e);
        e->transform.position.y += 8.0f;
        e->transform.position.y -= cosf(e->angle7B0) * 5.0f;
        e->angle7B0 += 0.15f;
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position, e->transform.rotation.y, step * 0.10471976f);
        WRAP(e->transform.rotation.y);
        e->value7B4 += step;
        if (e->value7B4 > 12.0f) {
            e->value7B4 = 12.0f;
        }
        fn_800FE808(e, e->value7B4 * step, e->transform.rotation.y);
        fn_800E36CC(e);
        if (e->transform.position.x >= 0.0f) {
            fn_800FE8C0(e, 1, 1);
            e->flags7A8 |= 1;
        }
        break;
    }
}
