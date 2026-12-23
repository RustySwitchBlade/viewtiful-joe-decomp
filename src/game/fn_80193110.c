#include "game.h"

#define PI 3.14159274f
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

/* The entity fields these functions touch, by offset. */
typedef struct Actor {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x90 - 0x88];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 timer9C;
    s16 value9E;
    u8 padA0[0xCE - 0xA0];
    u8 stateCE;
    u8 padCF[0x104 - 0xCF];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    u8 pad190[0x198 - 0x190];
    s32 value198;
    GameVec3 vector19C;
    u8 pad1A8[0x2C4 - 0x1A8];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    GameWorldObject *object774;
    u8 pad778[0x7EC - 0x778];
    f32 value7EC;
    u8 pad7F0[0xFAC - 0x7F0];
    s16 valueFAC;
    u8 padFAE[0x10E4 - 0xFAE];
    u8 value10E4;
} Actor;

/* A sprite (fn_800C5228). */
typedef struct Sprite {
    u8 pad0[0x98];
    f32 value98;
} Sprite;

/* A model node (fn_8019D610). */
typedef struct ModelNode {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct Marker {
    u32 flags;
    GameVec3 position;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[0x100 - 0x4];
    u32 flags100;
    u32 flags104;
    u8 pad108[0xA88 - 0x108];
    u32 flagsA88;
    u8 padA8C[0x1AF4 - 0xA8C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B28 - 0x1B0C];
    f32 value1B28;
    u8 pad1B2C[0xDF20 - 0x1B2C];
    Marker markerDF20;
    u8 padDF30[0x52488 - 0xDF30];
    Sprite *sprite52488;
} GameWords;

Actor *fn_8009F844(s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800A1780(Actor *, const GameVec3 *, f32);
void fn_8009FEC0(s32, s32, s32);
s32 fn_80129D10(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_801938AC(Actor *);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
Actor *fn_800F49B4(s32);
void fn_801AF594(s32);
void fn_800E2A5C(s32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_80189B14(void);
void fn_80193C44(Actor *);
void fn_80193E10(Actor *);
void fn_8018B500(s32, s32, s32);
void fn_8019CF9C(Actor *);
ModelNode *fn_8019D610(u32, s32);
void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);

/* The initial value of a local in both functions. */
const GameVec3 lbl_8020D278 __attribute__((section(".rodata"))) = { 256.0f, 224.0f, 0.0f };

/* A five-state controller, keyed on its own state91. States 0 and 2 wait until the entity fn_8009F844(0)
   returns is more than 60 and less than 180 from the player in z; states 1 and 3 set bit 0x40000 of
   value22C on the active world objects (all types but 0x64) and state 4 clears it. */
void fn_80193110(Actor *e) {
    GameVec3 offset;
    GameVec3 pos = lbl_8020D278;
    Actor *player = PLAYER;
    u32 *active = (u32 *)((u8 *)GAME + 0x4C2E0);
    f32 dist = 0.0f; /* matching aid: the initialiser puts the address of 0.0f in the entry block */
    Actor *o;
    Actor *found;
    Sprite *s;
    s32 i;

    switch (e->state91) {
    case 0:
        if (GW->flags104 & 0x80000000) {
            break;
        }
        o = fn_8009F844(0);
        if (o != NULL) {
            o->angle2EC = o->transform.rotation.y = PI;
            dist = o->transform.position.z - player->transform.position.z;
            dist = ABS(dist);
            if (dist < 180.0f && dist > 60.0f) {
                player->position184.z = 2400.0f;
                o->position184.z = 2560.0f;
                o->kind90 = 1;
                o->state91 = 2;
                o->state92 = 1;
                o->state93 = 1;
                fn_800E348C(o, 0xC, 0, 0x10, 4);
                offset.x = 0.0f;
                if (o->state93 & 1) {
                    offset.y = 80.0f;
                } else {
                    offset.y = 30.0f;
                }
                if (o->transform.rotation.y > 1.57079637f) {
                    offset.z = -95.0f;
                } else {
                    offset.z = 95.0f;
                }
                fn_800A1780(o, &offset, 1.1f);
                GAME->flagsA98 |= 0x200600;
                GAME->flagsA70 |= 0x08000000;
                GAME->flagsA80 |= 0x02800000;
                fn_8009FEC0(0, 3, 6);
                fn_8009FEC0(0xEA, 4, 6);
                fn_8009FEC0(0xEB, 4, 6);
                fn_80129D10(0, 0xAF);
                e->state91++;
            }
        }
        break;
    case 1:
        if (e->value9E == 10) {
            e->value198 = fn_800E28FC(0x4000000, 0, 0xFF, 10, 0);
        }
        GAME->flagsA80 |= 0x800000;
        if (e->value9E++ > 20) {
            GAME->flagsA98 &= ~0x80208600;
            GAME->flagsA80 |= 0x8000;
            o = fn_8009F844(0);
            if (o != NULL) {
                o->object774->flagsD0 |= 0x1000;
            }
            player->object774->flagsD0 |= 0x1000;
            fn_800E348C(player, 0x37, 0, 1, 0);
            player->vector19C.y = player->transform.position.y = player->position184.y = player->referenceY;
            fn_801938AC(e);
            if (e->value9E > 30) {
                o = fn_8009F844(0);
                if (o != NULL) {
                    s = fn_800C5228(0x64, 0, &pos, 0x400);
                    if (s != NULL) {
                        s->value98 = 6.0f;
                        GW->sprite52488 = s;
                    }
                    o->flags2C4 |= 0x40000;
                    player->flags2C4 |= 0x40000;
                    GW->entity0->flags2C4 |= 0x40000;
                    found = fn_800F49B4(0xEA);
                    if (found != NULL) {
                        found->flags2C4 |= 0x40000;
                    }
                    found = fn_800F49B4(0xEB);
                    if (found != NULL) {
                        found->flags2C4 |= 0x40000;
                    }
                    GAME->flagsA98 |= 0x200;
                    GAME->flagsA98 |= 0x200000;
                    fn_801AF594(0);
                    o->valueFAC = 800;
                    fn_800E2A5C(e->value198);
                    fn_800E28FC(0x14000000, 0xFF, 0, 0x1E, 0);
                    fn_800FE8C0(player, 6, 0);
                    if (player->value10E4 == 0) {
                        fn_800E348C(player, 0x37, 0, 1, 0);
                    } else {
                        fn_800E348C(player, 0, 0, 1, 0);
                    }
                    GAME->flagsA80 &= ~0x02000000;
                    GAME->flagsA80 &= ~0x00800000;
                    e->value9E = 0;
                    e->state91++;
                    player->value7EC = 0.0f;
                    player->position184.y = player->referenceY;
                    GAME->flagsA80 &= ~0x00800000;
                    for (i = 0; i < GAME->worldObjectCount; i++) {
                        if ((active[i >> 5] >> (i & 31)) & 1) {
                            GameWorldObject *object = &GAME->worldObjects[i];
                            if (object->type222 != 0x64) {
                                object->value22C |= 0x40000;
                            }
                        }
                    }
                }
            }
        }
        break;
    case 2:
        GAME->flagsA98 &= ~0x8000;
        if (e->value9E++ > 30) {
            o = fn_8009F844(0);
            if (o != NULL) {
                dist = o->transform.position.z - player->transform.position.z;
                dist = ABS(dist);
                if (dist < 180.0f && dist > 60.0f) {
                    o->value104 = 0.5f;
                    o->flags2C4 |= 0x40000;
                    o->kind90 = 1;
                    o->state91 = 2;
                    o->state92 = 1;
                    o->state93 = 1;
                    player->value104 = 1.0f;
                    if (o->transform.position.z > player->transform.position.z) {
                        player->angle2EC = 0.0f;
                    } else {
                        player->angle2EC = PI;
                    }
                    fn_800FE8C0(player, 6, 0);
                    if (player->value10E4 == 0) {
                        fn_800E348C(player, 0x37, 0, 1, 10);
                    } else {
                        fn_800E348C(player, 0, 0, 1, 10);
                    }
                    GAME->flagsA70 |= 0x08000000;
                    e->state91++;
                }
            }
        }
        break;
    case 3:
        GAME->flagsA98 &= ~0x8000;
        if (player->value10E4 == 0) {
            fn_80189B14();
        }
        fn_801938AC(e);
        fn_80193C44(e);
        fn_80193E10(e);
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                GameWorldObject *object = &GAME->worldObjects[i];
                if (object->type222 != 0x64) {
                    object->value22C |= 0x40000;
                }
            }
        }
        break;
    case 4:
        GAME->flagsA80 &= ~0x20000000;
        for (i = 0; i < GAME->worldObjectCount; i++) {
            if ((active[i >> 5] >> (i & 31)) & 1) {
                GameWorldObject *object = &GAME->worldObjects[i];
                if (object->type222 != 0x64) {
                    object->value22C &= ~0x40000;
                }
            }
        }
        GW->flagsA88 |= 0x200000;
        fn_80129D10(0, 0x8E);
        GW->flags100 |= 0x10000000;
        fn_8018B500(0x117, 3, 1);
        fn_8019CF9C(e);
        break;
    }
}

/* A four-state step keyed on stateCE, called by fn_80193110: it sets the camera vectors at Game+0x1AF4 and
   +0x1B00 from the positionA0 of the player's fn_8019D610(value84, 1); states 0 and 3 move them in z by a
   quarter of the z distance between the player and the entity fn_8009F844(0) returns. Every state stores
   fn_800E91BC's result in records18->value18. */
void fn_801938AC(Actor *e) {
    GameVec3 focus;
    GameRecord2C *record = GAME->records18;
    Marker *marker = &GW->markerDF20;
    Actor *player = PLAYER;
    f32 dist = 0.0f;
    GameVec3 pos = lbl_8020D278;
    Actor *o;
    ModelNode *node;

    switch (e->stateCE) {
    case 0:
        o = fn_8009F844(0);
        if (o != NULL) {
            GAME->flagsA8C |= 0x08000000;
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
        e->timer9C = 200;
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
        if (--e->timer9C < 0) {
            GAME->flagsA80 |= 0x20000000;
            e->timer9C = 0;
        }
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
