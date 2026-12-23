#include "game.h"
#include "game_entity.h"

/* One 0x18-byte record of the lists fn_80154008 walks; fn_801542B8 creates what it describes. */
typedef struct SpawnRecord {
    f32 limit0; /* the record is handled once the target's z18C is above this */
    u32 type;
    f32 x;
    f32 y;
    f32 z;
    u8 param14;
    u8 param15;
} SpawnRecord;

typedef struct SpawnTarget {
    u8 pad0[0x68];
    f32 z68;
    u8 pad6C[0x18C - 0x6C];
    f32 z18C;
} SpawnTarget;

typedef struct SpawnScript {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    u16 count9C;
    s16 list9E;
    s16 timerA0;
    u8 padA2[0xD8 - 0xA2];
    SpawnTarget *targetD8;
    u8 padDC[0x198 - 0xDC];
    u32 handled198[2]; /* one bit for each record of the current list, from the top bit down */
    s16 wait1A0;
} SpawnScript;

typedef struct Record60 {
    u8 pad0[0xC];
    f32 valueC;
    u8 pad10[0x60 - 0x10];
} Record60;

typedef struct SpawnGame {
    u8 pad0[0xF1];
    s8 kindF1;
    u8 padF2[0x120 - 0xF2];
    s32 flags120;
    u8 pad124[0xA70 - 0x124];
    u32 flagsA70;
    u8 padA74[0xA7C - 0xA74];
    u32 flagsA7C;
    u32 flagsA80;
    u8 padA84[0xA90 - 0xA84];
    u32 flagsA90[2];
    u8 padA98[0xC5C - 0xA98];
    s32 flagsC5C;
    u8 padC60[0x1DDC - 0xC60];
    Record60 *records1DDC;
} SpawnGame;

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))
#define GAME ((SpawnGame *)lbl_803381B0)

extern SpawnRecord *lbl_80241C54[];
extern SpawnRecord *lbl_80241C6C[];
extern SpawnRecord *lbl_80241C84[];
extern s32 lbl_80241CA0[];
extern s32 lbl_80241CB8[];
extern s32 lbl_80241CD0[];

GameEntity *fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void *memset();
s32 fn_801542B8(SpawnRecord *record, SpawnScript *script);
void fn_80154758(SpawnScript *script);
s32 fn_80154844(void);
void fn_801548C8(SpawnScript *script);
void fn_8018B500(s32, s32, s32);
void fn_8019CF9C(SpawnScript *script);

void fn_80153E7C(u8 *script)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *spawned;
    u8 state = AT(u8, script, 0x91);

    switch (state) {
    case 0:
        if (AT(s32, lbl_803381B0, 0x120) < 0) {
            if (AT(u32, lbl_803381B0, 0xA74) & 0x01000000) {
                AT(u8, script, 0x91)++;
                AT(u32, lbl_803381B0, 0xA80) |= 0x100;
            }
        } else {
            AT(u8, script, 0x91)++;
        }
        break;
    case 1:
        if (AT(s32, lbl_803381B0, 0x120) < 0) {
            AT(GameEntity *, script, 0xD8) =
                fn_800F47C8(-1, 0x40007, 0x61, 0, 0, 0.0f, 0.0f, AT(f32, player, 0x188), AT(f32, player, 0x18C), 0x202, 0);
            spawned = fn_800F47C8(-1, 0x48047, 0x62, 0, 0, 0.0f, 0.0f, AT(f32, player, 0x188), AT(f32, player, 0x18C), 0x202, 0);
            AT(GameEntity *, script, 0xDC) = spawned;
            if (spawned != NULL) {
                AT(GameEntity *, spawned, 0x808) = AT(GameEntity *, script, 0xD8);
            }
            spawned = fn_800F47C8(-1, 0x48047, 0x62, 1, 0, 0.0f, 0.0f, AT(f32, player, 0x188), AT(f32, player, 0x18C), 0x202, 0);
            AT(GameEntity *, script, 0xE0) = spawned;
            if (spawned != NULL) {
                AT(GameEntity *, spawned, 0x808) = AT(GameEntity *, script, 0xD8);
            }
            AT(u32, lbl_803381B0, 0xA70) |= 0x200;
            AT(u8, script, 0x91) = AT(s16, script, 0xA0) = 0;
            AT(u8, script, 0x90) = state;
        }
        break;
    }
}

/* Handles each record of the current list once the target has passed its limit. After the last record it moves to the
   next list and waits until fn_80154844 returns 0; kindF1 chooses the set of lists. */
void fn_80154008(SpawnScript *script)
{
    SpawnTarget *target = script->targetD8;
    Record60 *record60 = GAME->records1DDC;
    SpawnRecord *records;
    s16 count;
    s16 i;
    s32 listCount = 6;

    switch (GAME->kindF1) {
    case 1:
        break;
    case 2:
    case 3:
        listCount = 7;
        break;
    }
    if (GAME->flagsC5C >= 0) {
        switch (script->state91) {
        case 0:
            script->timerA0++;
            GAME->flagsA80 |= 0x100;
            if (script->timerA0 > 140) {
                script->state91++;
            }
            break;
        case 1:
            if (GAME->flags120 < 0) {
                GAME->flagsC5C |= 0x80000000;
                GAME->flagsA80 &= ~0x100;
                script->state91++;
            }
            break;
        }
    }
    if (!(GAME->flagsA70 & 0x08000000)) {
        if (fn_80154844() == 0) {
            script->wait1A0 = 0;
            memset(GAME->flagsA90, 0, 8);
            if (script->list9E < listCount) {
                GAME->flagsA7C &= ~0x80000000;
            }
        }
        record60->valueC = target->z68 - 1000.0f;
        fn_80154758(script);
        fn_801548C8(script);
        if (script->list9E >= listCount) {
            fn_8018B500(0x5C, 3, 1);
            fn_8019CF9C(script);
            return;
        }
        if (script->wait1A0 != 1) {
            switch (GAME->kindF1) {
            case 1:
                records = lbl_80241C6C[script->list9E];
                count = lbl_80241CB8[script->list9E];
                break;
            case 2:
            case 3:
                records = lbl_80241C84[script->list9E];
                count = lbl_80241CD0[script->list9E];
                break;
            default:
                records = lbl_80241C54[script->list9E];
                count = lbl_80241CA0[script->list9E];
                break;
            }
            for (i = 0; i < count; i++) {
                if (!(*(script->handled198 + (i >> 5)) & (0x80000000 >> (i & 31))) && target->z18C > records[i].limit0 &&
                    fn_801542B8(&records[i], script)) {
                    *(script->handled198 + (i >> 5)) |= 0x80000000 >> (i & 31);
                    if (i == count - 1) {
                        script->count9C = 0;
                        script->handled198[0] = 0;
                        script->list9E++;
                        script->wait1A0 = 1;
                        GAME->flagsA7C |= 0x80000000;
                    }
                }
            }
        }
    }
}
