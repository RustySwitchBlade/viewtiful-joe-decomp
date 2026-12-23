/* fn_8019916C: a controller's five steps, keyed on its state91. 0: waits until the entity fn_8009F844 returns
   is between 60 and 150 away from the player in z, then sets both entities' angles. 1 and 2: wait
   on timer9E; 2 also creates sprite 0x63. 3: calls three helpers and sets bit 0x40000 of
   flags22C on the active world objects. 4: clears that bit and calls fn_8019CF9C on the
   controller. The loops leave IS_KEPT types with value98 of 10 or more alone.
   fn_80199694: a four-state step of the same controller, keyed on its stateCE. */
#include "game.h"

#define PI 3.14159274f
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9E - 0x92];
    s16 timer9E;
    s16 valueA0;
    u8 padA2[0xCE - 0xA2];
    u8 stateCE;
} Ctl;

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x84 - 0x6C];
    u32 value84;
    u8 pad88[0x90 - 0x88];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0x104 - 0x94];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    u8 pad190[4];
    f32 angle194;
    u8 pad198[4];
    GameVec3 vector19C;
    u8 pad1A8[0x2C4 - 0x1A8];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x7EC - 0x2F0];
    f32 value7EC;
    u8 pad7F0[0x830 - 0x7F0];
    u8 state830;
    u8 pad831[0xFAC - 0x831];
    s16 valueFAC;
    u8 padFAE[0x1041 - 0xFAE];
    u8 state1041;
    u8 pad1042[0x1050 - 0x1042];
    s16 value1050;
    u8 pad1052[2];
    s16 value1054;
    u8 pad1056[0x10E4 - 0x1056];
    u8 value10E4;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A sprite (fn_800C5228), one of the world objects. */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x222 - 0x9C];
    u16 type222;
    u8 pad224[0x22C - 0x224];
    u32 flags22C;
} Sprite;

/* A model node (fn_8019D610). */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[0xA88 - 0x4];
    u32 flagsA88;
    u8 padA8C[0x1AF4 - 0xA8C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B28 - 0x1B0C];
    f32 value1B28;
    u8 pad1B2C[0xDF20 - 0x1B2C];
    Marker markerDF20;
    u8 padDF30[0x4C2E0 - 0xDF30];
    u32 active4C2E0[10]; /* one bit per world object; the animation table follows at 0x4C308 */
    u8 pad4C308[0x52488 - 0x4C308];
    Sprite *sprite52488;
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

Actor *fn_8009F844(s32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A5C(s32);
void fn_801AF594(s32);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_80189B14(void);
void fn_80199694(Ctl *);
void fn_801999EC(Ctl *);
void fn_80199B5C(Ctl *);
void fn_800A39E0(Actor *);
void fn_8018A744(Ctl *, s32);
void fn_8019CF9C(Ctl *);
ModelNode *fn_8019D610(u32, s32);
void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);

#define IS_KEPT(s) ((s)->type222 == 0x122 || (s)->type222 == 0x11F || (s)->type222 == 0x63)

/* The start value of pos in both functions. */
const GameVec3 lbl_8020D558 __attribute__((section(".rodata"))) = {256.0f, 224.0f, 0.0f};

void fn_8019916C(Ctl *e) {
    Actor *p = PLAYER;
    Actor *o = NULL;
    f32 dz = 0.0f; /* matching aid, as sprite's: these start values are never read, nor is o's */
    u32 *active = GW->active4C2E0;
    GameVec3 pos = lbl_8020D558;
    Sprite *sprite = NULL;
    Sprite *s;
    s32 i;

    switch (e->state91) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL) {
            dz = o->position60.z - p->position60.z;
            dz = ABS(dz);
            if (dz < 150.0f && dz > 60.0f) {
                o->kind90 = 1;
                o->state91 = 2;
                o->state92 = 1;
                o->state93 = 1;
                fn_800FE8C0(o, 6, 0);
                fn_800E348C(o, 0, 0, 1, 5);
                o->value104 = 0.5f;
                p->value104 = 1.0f;
                fn_800FE8C0(p, 6, 0);
                p->angle194 = 0.0f;
                p->angle2EC = 0.0f;
                o->angle194 = PI;
                o->angle2EC = PI;
                GAME->flagsA70 |= 0x08000000;
                GAME->flagsA80 |= 0x02000000;
                e->valueA0 = fn_800E28FC(0x04000000, 0, 0xFF, 0x14, 0);
                e->state91++;
            }
        }
        break;
    case 1:
        GAME->flagsA80 |= 0x00800000;
        if (e->timer9E++ > 20) {
            GAME->flagsA80 &= ~0x02000000;
            fn_800E348C(p, 0x37, 0, 1, 0);
            p->vector19C.y = p->position60.y = p->position184.y = p->referenceY;
            fn_80199694(e);
            if (e->timer9E > 30) {
                o = fn_8009F844(0);
                if (o != NULL) {
                    fn_801AF594(0);
                    o->valueFAC = 800;
                    fn_800E2A5C(e->valueA0);
                    fn_800E28FC(0x14000000, 0xFF, 0, 0x1E, 0);
                    fn_800FE8C0(p, 1, 0);
                    e->timer9E = 0;
                    e->state91++;
                    p->value7EC = 0.0f;
                    p->position184.y = p->referenceY;
                    GAME->flagsA80 &= ~0x02000000;
                    GAME->flagsA80 &= ~0x00800000;
                }
            }
        }
        break;
    case 2:
        if (e->timer9E++ > 30) {
            o = fn_8009F844(0);
            if (o != NULL) {
                o->flags2C4 |= 0x40000;
                p->flags2C4 |= 0x40000;
                GW->entity0->flags2C4 |= 0x40000;
                GAME->flagsA98 |= 0x200;
                GAME->flagsA98 |= 0x00240000;
                sprite = fn_800C5228(0x63, 0, &pos, 0x400);
                if (sprite != NULL) {
                    sprite->value98 = 10.0f;
                    GW->sprite52488 = sprite;
                }
                e->state91++;
            }
        }
        break;
    case 3:
        if (p->value10E4 == 0) {
            fn_80189B14();
        }
        fn_80199694(e);
        fn_801999EC(e);
        fn_80199B5C(e);
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                s = (Sprite *)&GAME->worldObjects[i];
                if (IS_KEPT(s) && s->value98 >= 10.0f) {
                    continue;
                }
                s->flags22C |= 0x40000;
            }
        }
        break;
    case 4:
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                s = (Sprite *)&GAME->worldObjects[i];
                if (IS_KEPT(s) && s->value98 >= 10.0f) {
                    continue;
                }
                s->flags22C &= ~0x40000;
            }
        }
        GW->flagsA88 |= 0x00200000;
        p->value104 = 1.0f;
        GAME->flagsA80 &= ~0x02000000;
        GAME->flagsA80 &= ~0x00800000;
        o = fn_8009F844(0);
        if (o != NULL) {
            fn_800A39E0(o);
        }
        /* As in the original, these are written even when o is NULL. */
        o->value1050 = 0;
        o->value1054 = 0;
        o->state1041 = 0;
        o->state830 = 0;
        fn_8018A744(e, 0);
        GAME->flagsA8C &= ~0x08000000;
        fn_8019CF9C(e);
        break;
    }
}

/* Sets the camera vectors at Game+0x1AF4 and +0x1B00 from the positionA0 of the player's
   fn_8019D610(value84, 1); states 0 and 3 move them in z by a quarter of the z distance between the
   player and the entity fn_8009F844(0) returns. Every state stores fn_800E91BC's result in
   records18->value18. */
void fn_80199694(Ctl *e) {
    GameVec3 focus;
    GameRecord2C *record = GAME->records18;
    Marker *marker = &GW->markerDF20;
    Actor *player = PLAYER;
    f32 dist = 0.0f;
    GameVec3 pos = lbl_8020D558;
    Actor *o;
    ModelNode *node;

    switch (e->stateCE) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL) {
            dist = player->position184.z - o->position184.z;
            GAME->value1C00 = GAME->value1BFC = 0.5f;
            GAME->flagsA78 |= 0x08000000;
            node = fn_8019D610(player->value84, 1);
            focus = node->positionA0;
            fn_80003480();
            GW->cameraTarget1AF4 = focus;
            GW->cameraPos1B00 = focus;
            GW->cameraTarget1AF4.z = focus.z - dist * 0.25f;
            GW->cameraPos1B00.z = focus.z - dist * 0.25f;
            GW->value1B28 = 30.0f;
            fn_800050EC(0, 0, 0);
            GAME->flagsA98 |= 0x100;
            marker->flags |= 1;
            marker->position = pos;
            GAME->flagsA80 |= 0x8000;
            e->stateCE++;
        }
        break;
    case 1:
        e->stateCE++;
        break;
    case 2:
        /* dist is still 0 here. */
        node = fn_8019D610(player->value84, 1);
        focus = node->positionA0;
        fn_80003480();
        GW->cameraTarget1AF4 = focus;
        GW->cameraPos1B00 = focus;
        GW->cameraTarget1AF4.z = focus.z - dist;
        GW->cameraPos1B00.z = focus.z - dist;
        GW->value1B28 = 30.0f;
        if (e->state91 > 2) {
            e->stateCE++;
            fn_800050EC(0, 0, 1);
        }
        /* fall through */
    case 3:
        o = fn_8009F844(0);
        if (o != NULL) {
            dist = player->position184.z - o->position184.z;
            node = fn_8019D610(player->value84, 1);
            focus = node->positionA0;
            GW->cameraTarget1AF4 = focus;
            GW->cameraPos1B00 = focus;
            GW->cameraTarget1AF4.z = focus.z - dist * 0.25f;
            GW->cameraPos1B00.z = focus.z - dist * 0.25f;
        }
        break;
    }
    record->value18 = fn_800E91BC(&GAME->position1AB8, &GAME->position19E8);
}
