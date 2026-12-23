/* The controller's steps, keyed on its stateCE. 0: once fn_8009F844 returns an entity, copies the position of the
   player's model node 4 to the camera's target and position, with half the z distance between the two entities
   taken off z, and keeps what fn_800E28FC returns in value9C. 1: once fn_800E2A20 returns nonzero for that,
   creates sprite 0x11E. 2: counts value9C down until it is negative. 2 and 3: the same two vectors, with a
   quarter of the z distance taken off. Up to state 2, value1B28 goes down by 0.5 a call. In every state, clears
   three pad fields while bit 0x10 of the entity's flags790 is set, and stores the result of fn_800E91BC for two
   Game vectors in the first record. */
#include "game.h"

/* The entity fields this function touches. */
typedef struct {
    u8 pad0[0x84];
    u32 model84;
    u8 pad88[0x184 - 0x88];
    GameVec3 position184;
    u8 pad190[0x2C4 - 0x190];
    u32 flags2C4;
    u8 pad2C8[0x790 - 0x2C8];
    u32 flags790;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A model node (fn_8019D610). */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x22C - 0x9C];
    u32 flags22C;
} Sprite;

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x9C];
    s16 value9C; /* what fn_800E28FC returned, then a countdown */
    u8 pad9E[0xCE - 0x9E];
    u8 stateCE;
    u8 padCF[0x158 - 0xCF];
    Sprite *sprite158;
} Ctl;

/* Controller input block at lbl_8026E940. */
typedef struct {
    u8 pad0[5];
    u8 triggerRight;
    u8 pad6[0x14 - 0x6];
    u32 held;
    u32 pressed;
} PadState;
extern PadState lbl_8026E940;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position4;
} Overlay;

/* Fields of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[0x1AF4 - 0x4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B28 - 0x1B0C];
    f32 value1B28;
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

Actor *fn_8009F844(s32);
ModelNode *fn_8019D610(u32, s32);
void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_801AF594(s32);
s32 fn_80129D10(s32, s32);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);

void fn_8019837C(Ctl *e) {
    Actor *p = PLAYER;
    Actor *o = NULL;
    GameRecord2C *record = GAME->records18;
    Overlay *overlay = (Overlay *)((u8 *)GAME + 0xDF20);
    GameVec3 node;
    GameVec3 center = {256.0f, 224.0f, 0.0f};
    GameVec3 pos = {256.0f, 224.0f, 0.0f};
    PadState *pad;
    ModelNode *n;
    Sprite *s;
    f32 dist;

    switch (e->stateCE) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL) {
            dist = p->position184.z - o->position184.z;
            GAME->flagsA78 |= 0x08000000;
            GAME->value1BFC = 0.5f;
            GAME->value1C00 = 0.5f;
            n = fn_8019D610(p->model84, 4);
            node = n->positionA0;
            fn_80003480();
            GW->cameraTarget1AF4 = node;
            GW->cameraPos1B00 = node;
            GW->cameraTarget1AF4.z = node.z - dist * 0.5f;
            GW->cameraPos1B00.z = node.z - dist * 0.5f;
            fn_800050EC(0, 0, 1);
            e->value9C = fn_800E28FC(0x04000000, 0, 0xFF, 0x14, 0);
            p->flags2C4 |= 0x40000;
            GW->entity0->flags2C4 |= 0x40000;
            GAME->flagsA98 |= 0x100;
            overlay->flags |= 1;
            overlay->position4 = center;
            fn_801AF594(3);
            fn_80129D10(0, 0xAF);
            e->stateCE++;
        }
        break;
    case 1:
        if (fn_800E2A20(e->value9C) != 0) {
            fn_800E2A5C(e->value9C);
            GAME->flagsA98 |= 0x100;
            GAME->flagsA98 |= 0x200200;
            GAME->flagsA8C |= 0x400000;
            s = fn_800C5228(0x11E, 0, &pos, 0x400);
            if (s != NULL) {
                s->value98 = 14.0f;
                s->flags22C |= 0x20000;
                e->sprite158 = s;
            }
            GAME->flagsA80 |= 0x8000;
            e->value9C = 0;
            e->stateCE++;
        }
        break;
    case 2:
        e->value9C--;
        if (e->value9C < 0) {
            e->stateCE++;
        }
        /* fall through */
    case 3:
        o = fn_8009F844(0);
        if (o != NULL) {
            dist = p->position184.z - o->position184.z;
            n = fn_8019D610(p->model84, 4);
            node = n->positionA0;
            GW->cameraTarget1AF4 = node;
            GW->cameraPos1B00 = node;
            GW->cameraTarget1AF4.z = node.z - dist * 0.25f;
            GW->cameraPos1B00.z = node.z - dist * 0.25f;
        }
        break;
    }
    if (e->stateCE <= 2) {
        GW->value1B28 -= 0.5f;
    }
    o = fn_8009F844(0);
    if (o != NULL && (o->flags790 & 0x10)) {
        pad = &lbl_8026E940;
        pad->held = 0;
        pad->pressed = 0;
        pad->triggerRight = 0;
    }
    record->value18 = fn_800E91BC(&GAME->position1AB8, &GAME->position19E8);
}
