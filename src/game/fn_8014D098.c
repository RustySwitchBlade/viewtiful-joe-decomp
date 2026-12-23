#include "game.h"

typedef struct {
    s32 value0;
    s32 kind;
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
    u8 value0, index, value2, value3;
    s16 value4, value6, value8;
    u8 valueA, valueB;
} WaveParams;

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xD4 - 0x91];
    u32 flagsD4;
    u8 padD8[0x1A0 - 0xD8];
    s16 steps1A0[16];
} Ctl;

/* Fields of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xF1];
    s8 valueF1;
    u8 padF2[0x144 - 0xF2];
    u32 flags144;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_8019CF9C(void *);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F844(s32);
void fn_8018D1FC(void *, s32, WaveParams *, SpawnGroup *, s32);

/* A sequence keyed on the controller's state: state 0 waits for a flag and creates one object;
   states 1 to 3 pass spawn tables to fn_8018D1FC until a step counter reaches its limit and the
   fn_8009F844 lookups give the expected result, then move on. */
void fn_8014D098(Ctl *e) {
    SpawnDesc tableA[3] = {
        {-1, 0x6B707, 0, 0, 0.0f, 10, 0.0f, 6900.0f, 4243.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 10, 0.0f, 6900.0f, 4300.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 0, 0.0f, 10, 0.0f, 6900.0f, 4344.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupA = {3, tableA};
    WaveParams paramsA = {0x12, 0, 4, 10, 60, 0, 0x400, 2, 0};
    SpawnDesc tableB[3] = {
        {-1, 0x6B707, 0, 1, 0.0f, 10, 0.0f, 6900.0f, 4243.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 1, 0.0f, 10, 0.0f, 6900.0f, 4300.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0, 1, 0.0f, 10, 0.0f, 6900.0f, 4344.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupB = {3, tableB};
    WaveParams paramsB = {0x12, 1, 2, 4, 60, 0, 0x400, 2, 0};
    SpawnDesc tableC[1] = {
        {-1, 0x6B707, 0x4C, 0, 0.0f, 10, 0.0f, 6900.0f, 4243.0f, 0x102111, 0xFF},
    };
    SpawnDesc tableD[2] = {
        {-1, 0x6B707, 11, 0, 0.0f, 10, 0.0f, 6900.0f, 4243.0f, 0x102111, 0xFF},
        {-1, 0x6B707, 0, 1, 0.0f, 10, 0.0f, 6900.0f, 4143.0f, 0x100111, 0xFF},
    };
    SpawnGroup groups[2] = {{1, tableC}, {2, tableD}};
    WaveParams params[2] = {
        {0x12, 2, 1, 1, 60, 0, 0x6400, 2, 0},
        {0x12, 2, 2, 2, 60, 0, (s16)0x8408, 2, 0},
    };
    GameEntity *obj;

    if (GAME_WORDS->flags144 & 0x10000000) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state90) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x100000) {
            lbl_803381B0->flagsAF0 &= ~0x200000;
            obj = fn_8009F3C4(-1, 0x1016B707, 0x5C, 2, 10, -1.5707964f, 1000.0f, 7020.0f, 4300.0f,
                              0x1000202, 0xFF, 0);
            if (obj != NULL) {
                obj->flagsA14 |= 0x40000000;
            }
            e->state90++;
        }
        break;
    case 1:
        fn_8018D1FC(e, 1, &paramsA, &groupA, 0);
        if (e->steps1A0[0] > 9 && fn_8009F844(0) == NULL) {
            e->flagsD4 &= ~0x80000000;
            e->state90++;
        }
        break;
    case 2:
        fn_8018D1FC(e, 1, &paramsB, &groupB, 0);
        if (e->steps1A0[1] > 3 && fn_8009F844(0) == NULL) {
            e->flagsD4 &= ~0x80000000;
            e->state90++;
        }
        break;
    case 3: {
        s32 count;
        s32 id;
        GameEntity *other;

        if (GAME_WORDS->valueF1 > 1) {
            count = 2;
            id = 11;
        } else {
            count = 1;
            id = 0x4C;
        }
        fn_8018D1FC(e, 2, params, groups, 0);
        if (e->steps1A0[2] >= count) {
            obj = fn_8009F844(id);
            other = fn_8009F844(0);
            if (obj == NULL && other != NULL) {
                e->state90++;
            }
        }
        break;
    }
    }
}
