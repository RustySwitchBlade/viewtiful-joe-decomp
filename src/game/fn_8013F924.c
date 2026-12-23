#include "game.h"

typedef struct {
    s32 parent;
    s32 type;
    s32 id;
    s32 variant;
    f32 angle;
    s32 value14;
    f32 x;
    f32 y;
    f32 z;
    s32 flags24;
    u8 group;
} SpawnDesc;

typedef struct {
    s32 count;
    SpawnDesc *table;
} SpawnGroup;

typedef struct {
    s8 value0, index, value2, value3;
    s16 value4, value6, value8;
    u8 valueA, valueB;
} WaveParams;

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 count9C;
    u8 pad9E[0xD4 - 0x9E];
    u32 flagsD4;
} Ctl;

/* The entity fields this function touches, by offset. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 kind94;
    u8 pad95[0x184 - 0x95];
    GameVec3 position184;
    u8 pad190[0x790 - 0x190];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    u8 pad7AC[0x1270 - 0x7AC];
} Actor;

/* The fields of the main work area (lbl_803381B0) used here. */
typedef struct {
    u8 pad0[0x4];
    Actor *actors;
    u8 pad8[0x38 - 0x8];
    s32 actorCount;
    u8 pad3C[0xF1 - 0x3C];
    s8 valueF1;
    u8 padF2[0x118 - 0xF2];
    u32 flags118;
    u8 pad11C[0x144 - 0x11C];
    u32 flags144;
    u8 pad148[0xC58 - 0x148];
    u32 flagsC58;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_8018D1FC(void *, s32, WaveParams *, SpawnGroup *, s32);

/* State 0 waits for a flag, then goes through the actors of kind 0 and 15: one more than 1500 from
   the player in z gets a flag, any other is counted in count9C, which is taken off the first group's
   count. States 0 and 1 each pass their tables to fn_8018D1FC, choosing one by valueF1; state 0 steps
   on at once and state 1 when a flag of flags144 is set. */
void fn_8013F924(Ctl *e) {
    GameEntity *player = &lbl_802C6280;
    SpawnDesc tableA[3] = {
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 950.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1150.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1620.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableB[3] = {
        {-1, 0x6B707, 15, 0, 0.0f, 0xFF, 0.0f, 0.0f, 950.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1150.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1620.0f, 0x100111, 0xFF},
    };
    WaveParams paramsA = {0x19, -1, 0, 0, 0, 0, 0, 0, 0};
    SpawnGroup groupA = {3, tableA};
    SpawnDesc tableC[7] = {
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1680.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 2000.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1700.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1600.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 2000.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1700.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableD[7] = {
        {-1, 0x6B707, 15, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 1, 0.0f, 0xFF, 0.0f, 0.0f, 1680.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 2, 0.0f, 0xFF, 0.0f, 0.0f, 2000.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1700.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 1, 0.0f, 0xFF, 0.0f, 0.0f, 1600.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 2, 0.0f, 0xFF, 0.0f, 0.0f, 2000.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 15, 0, 0.0f, 0xFF, 0.0f, 0.0f, 1700.0f, 0x100111, 0xFF},
    };
    SpawnDesc tableE[4] = {
        {-1, 0x6B707, 9, 2, 0.0f, 0xFF, 0.0f, 200.0f, 1100.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 9, 3, 0.0f, 0xFF, 0.0f, 200.0f, 1680.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 9, 2, 0.0f, 0xFF, 0.0f, 200.0f, 2000.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 9, 3, 0.0f, 0xFF, 0.0f, 200.0f, 1700.0f, 0x100111, 0x53},
    };
    WaveParams paramsB[2] = {
        {-1, 0, 3, 7, 30, 0, 12, 2, 0},
        {-1, 1, 2, 4, 30, 0, 12, 2, 0},
    };
    SpawnGroup groupsB[2] = {{7, tableC}, {4, tableE}};
    Actor *actor;

    switch (e->state91) {
    case 0:
        if (GAME->flagsC58 & 0x80000000) {
            for (actor = GAME->actors; actor < GAME->actors + GAME->actorCount; actor++) {
                if ((actor->flags8C & 7) == 7 && (actor->kind94 == 0 || actor->kind94 == 15)) {
                    if (ABS(actor->position184.z - player->position184.z) > 1500.0f) {
                        actor->flags7A8 |= 0x80000000;
                    } else {
                        actor->flags790 |= 0x100200;
                        actor->flags790 &= ~0x400;
                        e->count9C++;
                    }
                }
            }
            groupA.count -= e->count9C;
            if (GAME->valueF1 > 1) {
                groupA.table = tableB;
            } else {
                groupA.table = tableA;
            }
            fn_8018D1FC(e, 1, &paramsA, &groupA, 0);
            e->flagsD4 = 0;
            e->state91++;
        }
        break;
    case 1:
        if (GAME->valueF1 > 1) {
            groupsB[0].table = tableD;
        } else {
            groupsB[0].table = tableC;
        }
        fn_8018D1FC(e, 2, paramsB, groupsB, 0);
        if (GAME->flags144 & 0x80000000) {
            GAME->flags118 |= 8;
            e->state91++;
        }
        break;
    }
}
