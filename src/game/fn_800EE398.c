#include "game.h"
#include "game_entity.h"

/* The entity these functions work on; only the fields used here. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 id84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0xA4 - 0x96];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x7AC - 0xAC];
    GameVec3 position7AC;
    u8 pad7B8[0x7C4 - 0x7B8];
    s16 index7C4;
    u8 pad7C6[0x808 - 0x7C6];
    GameEntity *link808;
} MovingEntity;

/* The arguments fn_800DD9A0 makes an area from. */
typedef struct {
    s32 index;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    s32 value28;
    s8 shape;
    s8 kind;
    s8 mode;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    s32 value34;
} AreaInit;

/* An entry of the actor array: a GameEntity cut off at 0x1270, the array's stride. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0xB7C - 0x95];
    u32 bitsB7C[8]; /* numbered from the top bit of the first word */
    u8 padB9C[0x1270 - 0xB9C];
} Actor;

typedef struct {
    s32 flags;
    GameVec3 center;
    u8 pad10[0x28 - 0x10];
    void *entity; /* where fn_800EA618 starts writing */
    u8 pad2C[0x60 - 0x2C];
} Area;

/* Game with the fields it does not have yet. */
typedef struct {
    u8 pad0[4];
    Actor *actors;
    u8 pad8[0x10 - 8];
    GameWorldObject *worldObjects;
    u8 pad14[0x38 - 0x14];
    u32 actorCount;
    u8 pad3C[0x44 - 0x3C];
    u32 worldObjectCount;
    u8 pad48[0xA70 - 0x48];
    u32 flagsA70;
    u8 padA74[0xAA4 - 0xA74];
    u32 flagsAA4;
    u8 padAA8[0xAB0 - 0xAA8];
    u32 bitsAB0[8]; /* numbered from the top bit of the first word */
    u8 padAD0[0x1DDC - 0xAD0];
    Area *areas1DDC;
    u8 pad1DE0[0x4C2E0 - 0x1DE0];
    u32 usedBits[1]; /* 0x4C2E0: a bit per entry of worldObjects; the length is not known */
    u8 pad4C2E4[0x52484 - 0x4C2E4];
    f32 value52484;
} GameArea;

typedef struct {
    u8 pad0[0xA0];
    GameVec3 positionA0;
} ModelNode;

#define GAME ((GameArea *)lbl_803381B0)
#define BIT(bits, n) ((bits)[(n) >> 5] & (0x80000000 >> ((n) & 31)))

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
Area *fn_800DD9A0(GameEntity *entity, AreaInit *init);
int fn_800E348C(MovingEntity *entity, int a, int b, int c, int d);
void fn_800EA618(void *link, MovingEntity *entity, int mode);
ModelNode *fn_8019D610(u32 id, s32 index);
void fn_80129D10(s32, s32);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
void fn_800EE918(MovingEntity *entity);
int fn_800E36CC(void *entity);
void fn_800EE754(MovingEntity *entity, GameVec3 delta);

/* Creates link808, copies the position to position7AC and calls fn_800DD9A0 for link808 three times. Then sets index7C4
   by state95, which must be 0 or 1, and calls fn_800EA618 for that entry of areas1DDC if bit 0 of its flags is set. */
void fn_800EE398(MovingEntity *entity)
{
    Area *area = NULL;
    AreaInit inits[2] = {
        { -1, { 0.0f, -0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 80.0f, 80.0f, 0.0f }, 0xF, 1, 3, -1, 0, 10, { 0, 0, 0 }, 0 },
        { -1, { 0.0f, 300.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 50.0f, 1000.0f, 0.0f }, 0xF, 1, 4, 0, 0, 10, { 0, 0, 0 }, 0 },
    };
    GameEntity *link;

    link = fn_800F47C8(-1, 7, 0x22, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    entity->link808 = link;
    if (link != NULL) {
        entity->position7AC = entity->transform.position;
        link->flags8C |= 0x2000;
        fn_800DD9A0(link, &inits[0]);
        fn_800E348C(entity, 0, 0, 0, 0);
        entity->kind90 = 1;
        link->flags8C |= 0x10000;
        inits[1].center.z = 400.0f;
        fn_800DD9A0(link, &inits[1]);
        inits[1].center.z = -400.0f;
        fn_800DD9A0(link, &inits[1]);
    }
    GAME->flagsA70 |= 0x200;
    if (entity->state95 == 0) {
        area = &GAME->areas1DDC[5];
        entity->index7C4 = 5;
    } else if (entity->state95 == 1) {
        area = &GAME->areas1DDC[6];
        entity->index7C4 = 6;
    }
    if (area->flags & 1) {
        area->center.x = 0.0f;
        area->center.y = 550.0f;
        area->center.z = 0.0f;
        fn_800EA618(&area->entity, entity, 0);
    }
}

/* Moves link808 to the node fn_8019D610 returns. In state91 1 it raises valueA4, at most to twice dt, adds an offset with
   valueA4 as its z to position7AC and copies that to the position. Every call passes the offset, 0 in other states, to
   fn_800EE754 and counts valueA8 down to 0. */
void fn_800EE58C(MovingEntity *entity)
{
    GameEntity *link = entity->link808;
    GameVec3 delta = { 0.0f, 0.0f, 0.0f };
    f32 dt = GAME->value52484;

    link->transform.position = fn_8019D610(entity->id84, 1)->positionA0;
    switch (entity->state91) {
    case 0:
        link->flags8C &= ~0x8000;
        break;
    case 1:
        if (entity->index7C4 == 0) {
            fn_80129D10(1, 5);
            entity->index7C4 = 1;
        }
        if (GAME->flagsAA4 & 0x8000000) {
            dt = 5.0f;
        }
        entity->valueA4 += dt * 0.02;
        if (entity->valueA4 > dt * 2.0f) {
            entity->valueA4 = dt * 2.0f;
        }
        delta.z = entity->valueA4;
        delta.y = link->transform.position.y - link->value260;
        link->flags8C |= 0x8000;
        PSVECAdd(&entity->position7AC, &delta, &entity->position7AC);
        entity->transform.position = entity->position7AC;
        break;
    }
    fn_800EE754(entity, delta);
    entity->valueA8 -= 0.5f;
    if (entity->valueA8 < 0.0f) {
        entity->valueA8 = 0.0f;
    }
    fn_800EE918(entity);
    entity->transform.position.y = link->referenceY;
    fn_800E36CC(entity);
}

/* Adds delta to the position of each actor of certain kinds whose bit index7C4 of bitsB7C is set, to that of
   lbl_802C6280 if the same bit of bitsAB0 is set, and to the world objects that are in use and pass the flag tests. */
void fn_800EE754(MovingEntity *entity, GameVec3 delta)
{
    GameEntity *player = &lbl_802C6280;
    u32 *used = GAME->usedBits;
    Actor *actor;
    s16 i;

    for (actor = GAME->actors; actor < &GAME->actors[GAME->actorCount]; actor++) {
        if ((actor->flags8C & 7) &&
            (actor->state94 == 0 || actor->state94 == 0xF || actor->state94 == 0xC || actor->state94 == 0xD ||
             actor->state94 == 0xB || actor->state94 == 0xBB || actor->state94 == 0xC2)) {
            if (BIT(actor->bitsB7C, entity->index7C4)) {
                PSVECAdd(&actor->transform.position, &delta, &actor->transform.position);
            }
        }
    }
    for (i = 0; i < GAME->worldObjectCount; i++) {
        if ((used[i >> 5] >> (i & 31)) & 1) {
            GameWorldObject *object = &GAME->worldObjects[i];

            if (object->flagsD0 & 0x1000) {
                continue;
            }
            if (object->flagsD0 & 0x200000) {
                continue;
            }
            if (object->flags300 & 1) {
                fn_800E9C34(object, &delta, 1);
            }
        }
    }
    if (BIT(GAME->bitsAB0, entity->index7C4)) {
        PSVECAdd(&player->transform.position, &delta, &player->transform.position);
    }
}
