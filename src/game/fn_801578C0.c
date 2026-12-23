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

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 phase;
    u8 pad93[0xA4 - 0x93];
    f32 timerA4;
    u8 padA8[0xD4 - 0xA8];
    GameEntity *objD4;
    u8 padD8[0x114 - 0xD8];
    GameEntity *obj114;
    u8 pad118[0x124 - 0x118];
    GameEntity *obj124;
    GameEntity *obj128;
    s32 handle12C;
    u8 pad130[0x1A0 - 0x130];
    s16 steps[16];
    u32 step1C0;
} Ctl578C0;

/* Fields of the main work area that game.h does not name yet. */
typedef struct {
    u8 pad0[0xF1];
    s8 valueF1;
    u8 padF2[0x1AF4 - 0xF2];
    GameVec3 cameraTarget1AF4;
} GameView;

#define VIEW ((GameView *)lbl_803381B0)

extern GameEntity lbl_802C6280;

int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8018D1FC(Ctl578C0 *, s32, WaveParams *, SpawnGroup *, s32);
void *fn_8009F844(s32);
s32 fn_8009F7C4(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8018A744(void *e, int a);
void fn_8018B180(s32, s32);
void fn_800D75D4(s32);

/* Steps through eight phases: phase 0 creates one object, phases 1 to 5 pass a spawn table each to
 * fn_8018D1FC, phase 6 runs a four-step sequence of its own, and phase 7 compares positions and
 * advances the outer state. */
void fn_801578C0(Ctl578C0 *e) {
    SpawnDesc tableA[3] = {
        {-1, 0x6B707, 0xC3, 2, 0, 0, 0.0f, 0.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xC3, 2, 0, 0, 0.0f, 0.0f, -250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xC3, 2, 0, 0, 0.0f, 0.0f, -150.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupA = {3, tableA};
    WaveParams waveA = {5, 0, 4, 4, 0x3C, 0, 0x401, 2, 0};
    SpawnDesc tableB[3] = {
        {-1, 0x6B707, 0xC3, 1, 0, 0, 0.0f, 0.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xC3, 1, 0, 0, 0.0f, 0.0f, -250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xC3, 1, 0, 0, 0.0f, 0.0f, -150.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupB = {3, tableB};
    WaveParams waveB = {5, 1, 4, 4, 0x1E, 0, 0x401, 2, 0};
    SpawnDesc tableC[3] = {
        {-1, 0x6B707, 0xC, 0, 0, 0, 0.0f, 0.0f, 200.0f, 0x100111, 1},
        {-1, 0x6B707, 0xC, 0, 0, 0, 0.0f, 0.0f, -250.0f, 0x100111, 1},
        {-1, 0x6B707, 0xC, 0, 0, 0, 0.0f, 0.0f, -150.0f, 0x100111, 1},
    };
    SpawnGroup groupC = {3, tableC};
    WaveParams waveC = {5, 3, 2, 2, 0x1E, 0, 0x401, 2, 0};
    SpawnDesc tableD[3] = {
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, 200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, -250.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0xF, 0, 0, 0, 0.0f, 0.0f, -150.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupD = {3, tableD};
    WaveParams waveD = {5, 4, 3, 3, 0x1E, 0, 0x401, 2, 0};
    SpawnDesc tableE[2] = {
        {-1, 0x6B707, 0x4C, 1, 0, 0, 0.0f, 0.0f, -200.0f, 0x100111, 0xFF},
        {-1, 0x6B707, 0x4C, 1, 0, 0, 0.0f, 0.0f, 200.0f, 0x100111, 0xFF},
    };
    SpawnGroup groupE = {2, tableE};
    WaveParams waveE = {5, 2, 2, 2, 0x3C, 0, 0x401, 1, 0};
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj = e->obj128;
    GameEntity *obj114 = e->obj114;
    GameEntity *obj124 = e->obj124;

    switch (e->phase) {
    case 0:
        e->handle12C = fn_800F47C8(-1, 0x40003, 0x5A, 0, 0xFF, 0.0f, 0.0f, 1300.0f, obj114->position184.z, 0x202, 0);
        e->phase++;
        break;
    case 1:
        fn_8018D1FC(e, 1, &waveA, &groupA, 0);
        if (e->steps[0] > 3) {
            obj = fn_8009F844(0xC3);
            if (obj == NULL) {
                e->phase++;
                e->timerA4 = 0.0f;
                e->objD4 = NULL;
            }
        }
        break;
    case 2:
        fn_8018D1FC(e, 1, &waveB, &groupB, 0);
        if (e->steps[1] > 3) {
            obj = fn_8009F844(0xC3);
            if (obj == NULL) {
                e->phase++;
                e->timerA4 = 0.0f;
                e->objD4 = NULL;
            }
        }
        break;
    case 3:
        fn_8018D1FC(e, 1, &waveC, &groupC, 0);
        if (e->steps[3] > 1) {
            obj = fn_8009F844(0xC);
            if (obj == NULL) {
                e->phase++;
                e->timerA4 = 0.0f;
                e->objD4 = NULL;
            }
        }
        break;
    case 4:
        if (VIEW->valueF1 > 1) {
            fn_8018D1FC(e, 1, &waveD, &groupD, 0);
            if (e->steps[4] > 2) {
                obj = fn_8009F844(0xF);
                if (obj == NULL) {
                    e->phase++;
                    e->timerA4 = 0.0f;
                    e->objD4 = NULL;
                }
            }
        } else {
            e->phase++;
        }
        break;
    case 5:
        fn_8018D1FC(e, 1, &waveE, &groupE, 0);
        if (e->objD4 != NULL && fn_8009F844(0x4C) == NULL) {
            e->phase++;
        }
        break;
    case 6:
        switch (e->step1C0) {
        case 0:
            if (fn_8009F7C4(0x4C)) {
                e->timerA4 = 0.0f;
                e->step1C0++;
            }
            break;
        case 1:
            e->timerA4 += 1.0f;
            if (e->timerA4 > 60.0f) {
                fn_8012A478();
                e->step1C0++;
            }
            break;
        case 2:
            if (fn_8012A4B0()) {
                GameEntity *spawned;

                fn_8018A344(3, 3);
                fn_8009FEC0(0xB1, 3, 6);
                fn_8009FEC0(0x38, 4, 6);
                fn_8009FEC0(0x39, 4, 6);
                lbl_803381B0->flagsA70 |= 8;
                lbl_803381B0->flagsA80 |= 0xC0000;
                spawned = fn_8009F3C4(0, 0x2006B707, 0xB1, 0, 0, 0.0f, 0.0f, 500.0f, 4000.0f, 0x1202, 0xFF, 0);
                if (spawned != NULL) {
                    fn_800FE8C0(spawned, 6, 0);
                }
                fn_800050EC(0, 0, 0);
                fn_80004FF8(895.0f, 140.0f, 3000.0f, 0.04f, 4.71f, 330.0f);
                e->timerA4 = 0.0f;
                e->step1C0++;
                lbl_803381B0->flagsA90 |= 0x200;
            }
            break;
        case 3:
            obj = fn_8009F844(0xB1);
            if (obj != NULL) {
                VIEW->cameraTarget1AF4 = obj->transform.position;
                VIEW->cameraTarget1AF4.y += 40.0f;
                if (obj->state7E7 == 0) {
                    e->timerA4 += 1.0f;
                    if (e->timerA4 > 120.0f) {
                        fn_800FE8C0(obj, 1, 0);
                        lbl_803381B0->flagsA80 &= ~0x80000;
                        fn_8018A744(e, 0);
                        e->phase++;
                        lbl_803381B0->flagsA90 &= ~0x200;
                    }
                }
            }
            break;
        }
        break;
    case 7:
        if (player->position184.z > obj114->position184.z + 200.0f) {
            obj->flagsA14 &= ~0x08000000;
            obj->value9EC = obj124->position184.z;
            fn_8018B180(1, 1);
            fn_800D75D4(0xD);
            e->state++;
        }
        break;
    }
}
