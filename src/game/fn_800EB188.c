#include "game.h"

/* The entity fields this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    f32 value78;
    f32 value7C;
    f32 scale80;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 state94;
    u8 pad95[0xA2 - 0x95];
    s16 countA2;
    f32 valueA4;
    f32 valueA8;
    f32 timerAC;
    u8 padB0[0xF4 - 0xB0];
    f32 valueF4;
    u8 padF8[0x250 - 0xF8];
    struct Actor *link250;
    u8 pad254[0x25C - 0x254];
    GameVec3 position25C;
    u8 pad268[0x277 - 0x268];
    u8 alpha277;
    u8 pad278[0x2C0 - 0x278];
    u8 state2C0;
    u8 pad2C1[0x2D4 - 0x2C1];
    f32 referenceY;
    u8 pad2D8[0x2E0 - 0x2D8];
    f32 limit2E0;
    u8 pad2E4[0x2FC - 0x2E4];
    u32 flags2FC;
    u8 pad300[0x794 - 0x300];
    u8 group794;
    u8 pad795[0x7AC - 0x795];
    GameVec3 target7AC;
    u8 pad7B8[0x7C0 - 0x7B8];
    f32 angle7C0;
    u8 pad7C4[0x2940 - 0x7C4];
    struct Actor *targets2940[5];
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

int fn_800E348C(Actor *, int, int, int, int);
int fn_800E36CC(Actor *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
f32 fn_800E9124(const GameVec3 *, const GameVec3 *);
f32 fn_800E93E8(f32, f32, f32);
void fn_800EA618(void *, Actor *, int);
void fn_800EBA14(Actor *, Actor *);
void fn_800F89C4(GameMatrix, GameVec3);
void fn_800FE8C0(Actor *, int, int);
struct HitRecord *fn_800FE970(Actor *, Actor *, s32, GameVec3 *, f32, u32, s8);
int fn_80129D10(int, int);
void fn_8019C7CC(Actor *);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);

/* Moves the entity by 20 * dt along angle7C0, which turns towards target7AC in the y/z plane.
   state92: 0 takes its position from link250 and sets target7AC to a point near the player, 1 waits, 2 to 4
   go through the player's targets2940, taking the next one when the distance is 100 or less or after 100
   units of timerAC, and 200 stops turning. It ends (fn_800FE8C0) when valueA8 passes 240 or after 5 calls
   with state2C0 set, 10 when state94 is 0xF8; otherwise every call ends in fn_800FE970. */
void fn_800EB188(Actor *e) {
    Actor *player = PLAYER;
    f32 dt = lbl_803381B0->value52484;
    GameVec3 move;
    GameVec3 rotation;
    GameVec3 from;
    GameVec3 to;
    GameMatrix matrix;
    Actor *link;
    Actor *target;
    f32 angle;

    switch (e->state92) {
    case 0:
        fn_800E348C(e, 3, 0, 1, 0);
        fn_80129D10(0, 0x3B);
        link = e->link250;
        e->flags8C |= 0x40000;
        e->group794 = link->group794;
        e->rotation.y = link->rotation.y;
        fn_800F89C4(matrix, link->rotation);
        PSMTXMultVec(matrix, &e->position, &e->position);
        PSVECAdd(&e->position, &link->position, &e->position);
        fn_800EA618(&e->link250, 0, 0);
        e->limit2E0 = link->limit2E0;
        e->position25C = e->position;
        e->referenceY = link->referenceY;
        e->target7AC.x = player->position.x;
        e->target7AC.y = player->position.y + 100.0f;
        if (player->rotation.y > 1.5707964f) {
            e->target7AC.z = player->position.z - 500.0f;
        } else {
            e->target7AC.z = player->position.z + 500.0f;
        }
        e->angle7C0 = -fn_800E9124(&e->position, &e->target7AC);
        e->rotation.x = 0.0f;
        e->rotation.z = 0.0f;
        e->value78 = 1.0f;
        e->value7C = 1.0f;
        e->scale80 = 1.0f;
        e->state2C0 = 0;
        e->countA2 = 0;
        e->valueA4 = 0.0f;
        fn_800EBA14(e, player);
        e->state92++;
        /* fall through */
    case 1:
        e->valueA4 += dt;
        if (e->valueA4 > 15.0f) {
            e->state92++;
        }
        break;
    case 2:
        fn_800E348C(e, 2, (u32)(e->valueF4 + 2.0f), 1, 6);
        e->state93 = 0;
        e->flags8C |= 0x800000;
        e->state92++;
        /* fall through */
    case 3:
        if (player->targets2940[e->state93] != NULL) {
            e->valueA4 = 0.0f;
            e->timerAC = 0.0f;
            e->state92++;
        }
        /* fall through */
    case 4:
        if (player->targets2940[e->state93] != NULL) {
            target = player->targets2940[e->state93];
            if (target->flags8C & 1) {
                e->target7AC.x = target->position.x;
                e->target7AC.y = target->position.y + 80.0f;
                e->target7AC.z = target->position.z;
            } else {
                player->targets2940[e->state93] = NULL;
            }
        }
        e->timerAC += dt;
        from = e->position;
        from.x = 0.0f;
        to = e->target7AC;
        to.x = 0.0f;
        if (fn_800E90A4(&from, &to) <= 10000.0f || e->timerAC > 100.0f) {
            e->state92 = 3;
            e->state93++;
            if (e->state93 > 4) {
                e->state92 = 200;
                e->valueA8 = 228.0f;
            }
        }
        break;
    }

    fn_800E36CC(e);
    move.x = 0.0f;
    move.y = 0.0f;
    move.z = 20.0f;
    if (e->state92 < 200) {
        from = e->position;
        from.x = 0.0f;
        to = e->target7AC;
        to.x = 0.0f;
        angle = fn_800E9124(&from, &to);
        e->angle7C0 += fn_800E93E8(e->angle7C0, -angle, dt * 0.13962634f);
    }
    rotation.x = e->angle7C0;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    fn_800F89C4(matrix, rotation);
    PSMTXMultVec(matrix, &move, &move);
    e->position.x += move.x * dt;
    e->position.y += move.y * dt;
    e->position.z += move.z * dt;
    if (e->position.y < e->referenceY && (e->flags2FC & 0xFF000000) != 0x7F000000) {
        e->position25C.y = e->referenceY;
        e->position.y = e->referenceY;
    }

    e->valueA8 += dt;
    if (e->state2C0 != 0) {
        e->state2C0 = 0;
        e->countA2++;
        if (e->state94 == 0xF8) {
            if (e->countA2 > 9) {
                fn_800FE8C0(e, 2, 0);
                return;
            }
        } else if (e->countA2 > 4) {
            fn_800FE8C0(e, 2, 0);
            return;
        }
    }
    if (e->valueA8 > 240.0f) {
        fn_800FE8C0(e, 2, 0);
        return;
    }
    if (e->state94 == 0xF8) {
        fn_800FE970(player, e, 0, NULL, 35.0f, 0x20A800, 10);
    } else {
        fn_800FE970(player, e, 0, NULL, 35.0f, 0x20A800, 20);
    }
}

/* state92: 0 clears valueA4, 1 adds dt to it and, from 6 up to 20, calls fn_800FE970 for three points along z, 2 sets
   alpha277 to 250, 3 lowers it by 20 per call. fn_8019C7CC is called when alpha277 drops below 20, or in state 1 when the
   player's kind90 and state91 are not 1 and 3. */
void fn_800EB7D8(Actor *e) {
    Actor *player = PLAYER;
    f32 dt = lbl_803381B0->value52484;
    GameVec3 offset;

    switch (e->state92) {
    case 0:
        e->state92++;
        e->valueA4 = 0.0f;
        /* fall through */
    case 1:
        e->valueA4 += dt;
        if (player->kind90 == 1 && player->state91 == 3) {
            if (e->valueA4 >= 20.0f) {
                e->state92++;
            } else if (e->valueA4 >= 6.0f) {
                offset.x = 0.0f;
                offset.y = 0.0f;
                offset.z = 70.0f;
                fn_800FE970(player, e, 0, &offset, 20.0f, 0x20A800, 30);
                offset.z = 35.0f;
                fn_800FE970(player, e, 0, &offset, 20.0f, 0x20A800, 30);
                offset.z = 0.0f;
                fn_800FE970(player, e, 0, &offset, 20.0f, 0x20A800, 30);
            }
        } else {
            fn_8019C7CC(e);
        }
        break;
    case 2:
        e->state92++;
        e->alpha277 = 250;
        e->flags8C = (e->flags8C & ~0x700) | 0x10;
        /* fall through */
    case 3:
        e->alpha277 -= 20;
        if (e->alpha277 < 20) {
            fn_8019C7CC(e);
        }
        break;
    }
}
