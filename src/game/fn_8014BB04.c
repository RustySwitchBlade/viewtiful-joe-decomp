#include "game.h"

typedef struct {
    s32 id;
    s32 flags;
    s32 kind;
    s32 variant;
    s32 value10;
    s32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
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
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xD4 - 0x92];
    u32 flagsD4;
    GameEntity *entityD8;
    GameEntity *entityDC;
    u8 padE0[0x1A0 - 0xE0];
    s16 steps[16];
} Ctl;

void fn_8018D1FC(void *, s32, WaveParams *, SpawnGroup *, s32);
GameEntity *fn_8009F844(s32);
void fn_8018B180(s32, s32);

/* Steps through state91. State 0 waits for a flag of the work area and for two state bytes of entityD8, states 1 and 2
   pass a spawn table each to fn_8018D1FC until enough steps are counted and fn_8009F844(0) finds nothing, and state 3
   waits until fn_8009F844(8) finds nothing. The third table is passed once, on leaving state 2. */
void fn_8014BB04(Ctl *e) {
    SpawnDesc tableA[3] = {
        {-1, 0x6B707, 0, 0, 0, 2, 0.0f, 2300.0f, 2100.0f, 0x100511, 0xFF},
        {-1, 0x6B707, 0, 0, 0, 2, 0.0f, 2300.0f, 2200.0f, 0x100511, 0xFF},
        {-1, 0x6B707, 0, 0, 0, 2, 0.0f, 2300.0f, 2300.0f, 0x100511, 0xFF},
    };
    SpawnGroup groupA = {3, tableA};
    WaveParams waveA = {6, 0, 4, 10, 0x3C, 0, 0x400, 2, 0};
    SpawnDesc tableB[3] = {
        {-1, 0x6B707, 0, 2, 0, 2, 0.0f, 2300.0f, 2100.0f, 0x100511, 0xFF},
        {-1, 0x6B707, 0, 2, 0, 2, 0.0f, 2300.0f, 2200.0f, 0x100511, 0xFF},
        {-1, 0x6B707, 0, 2, 0, 2, 0.0f, 2300.0f, 2300.0f, 0x100511, 0xFF},
    };
    SpawnGroup groupB = {3, tableB};
    WaveParams waveB = {6, 1, 2, 4, 0x3C, 0, 0x400, 2, 0};
    SpawnDesc tableC[2] = {
        {-1, 0x6B707, 8, 0, 0, 2, 0.0f, 2300.0f, 2100.0f, 0x100511, 0xFF},
        {-1, 0x6B707, 8, 0, 0, 2, 0.0f, 2300.0f, 2300.0f, 0x2100511, 0xFF},
    };
    SpawnGroup groupC = {2, tableC};
    WaveParams waveC = {6, 2, 2, 2, 0x3C, 0, 0x408, 1, 0};
    GameEntity *entity = e->entityD8;
    GameEntity *other = e->entityDC;

    switch (e->state91) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x2000000) {
            if (entity->kind90 == 2 && entity->state92 == 4) {
                other->flagsA14 |= 0x40000000;
                fn_8018B180(2, 1);
                e->state91++;
            }
        }
        break;
    case 1:
        fn_8018D1FC(e, 1, &waveA, &groupA, 0);
        if (e->steps[0] > 9 && fn_8009F844(0) == NULL) {
            e->flagsD4 &= 0x7FFFFFFF;
            e->state91++;
        }
        break;
    case 2:
        fn_8018D1FC(e, 1, &waveB, &groupB, 0);
        if (e->steps[1] > 3 && fn_8009F844(0) == NULL) {
            e->flagsD4 &= 0x7FFFFFFF;
            fn_8018D1FC(e, 1, &waveC, &groupC, 0);
            e->state91++;
        }
        break;
    case 3:
        if (fn_8009F844(8) == NULL) {
            e->state91++;
        }
        break;
    }
}
