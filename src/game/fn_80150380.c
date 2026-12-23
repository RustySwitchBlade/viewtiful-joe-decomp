#include "game.h"

/* An 0x1270-byte entry of the work area's entity list; only the fields used here are named. */
typedef struct ListEntity {
    u8 pad0[0x84];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 kind94;
    u8 state95;
    u8 pad96[0xB0 - 0x96];
    f32 timerB0;
    u8 padB4[0x19C - 0xB4];
    GameVec3 vector19C;
    u8 pad1A8[0x7A8 - 0x1A8];
    u32 flags7A8;
    u8 pad7AC[0x7D0 - 0x7AC];
    u8 flag7D0;
    u8 pad7D1[0xFE0 - 0x7D1];
    GameWorldObject *objectFE0;
    u8 padFE4[0x1270 - 0xFE4];
} ListEntity;

/* Game work-area fields used here that game.h does not name. */
typedef struct GameView80150380 {
    u8 pad0[4];
    ListEntity *entities4;
    u8 pad8[0x38 - 8];
    u32 entityCount38;
    u8 pad3C[0x11C - 0x3C];
    u32 flags11C;
} GameView80150380;

#define GAME_VIEW ((GameView80150380 *)lbl_803381B0)

/* The state object this handler runs on. */
typedef struct Script80150380 {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    ListEntity *entityD8;
} Script80150380;

typedef struct SpawnDef {
    s32 value0;
    s32 type4;
    s32 value8;
    s32 valueC;
    f32 value10;
    s32 value14;
    GameVec3 position;
    s32 value24;
    s32 value28;
} SpawnDef;

GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
GameEntity *fn_800F4758(SpawnDef *);
ListEntity *fn_8009F844(s32);
void fn_8014CF18(GameVec3 *position, int kind, f32 rotationY, f32 value, f32 offset);
s32 fn_80189E50(s32, void *);
GameWorldObject *fn_800C503C(s32, s32, u32, s32);
void fn_8018B180(s32, s32);

/*
 * Three-step handler stepped by state91. Step 0 creates seven 0x332 objects at fixed positions,
 * step 1 spawns an entity at entityD8's vector19C, and step 2 calls fn_8014CF18 on a timer while
 * fn_8009F844 finds no entity of kind 0x7E and updates the ones that exist. Step 1 runs on into step 2.
 * Step 0 also sets position, which it never reads; the original has those stores too.
 */
void fn_80150380(Script80150380 *script)
{
    ListEntity *entity = script->entityD8;
    f32 delta = lbl_803381B0->value52484;
    GameVec3 position;
    SpawnDef def = { -1, 7, 0x77, 0, 0.0f, 0xFF, { 0.0f, 0.0f, 0.0f }, 0, 0 };
    GameVec3 positions[7] = {
        { 1210.0f, 10210.0f, 56.0f },
        { 1149.0f, 10210.0f, 84.7f },
        { 1112.0f, 10210.0f, 138.2f },
        { 1112.0f, 10210.0f, 153.2f },
        { 1112.0f, 10210.0f, 168.2f },
        { 1153.0f, 10210.0f, 220.6f },
        { 1215.0f, 10210.0f, 245.2f },
    };
    GameWorldObject *object;
    GameEntity *spawned;
    s16 i;

    switch (script->state91) {
    case 0:
        position.x = 1246.0f;
        position.y = 10300.0f;
        position.z = 148.0f;
        for (i = 0; i < 7; i++) {
            object = fn_800C513C(0x332, 1, &positions[i]);
            if (object != NULL) {
                object->position90.z = 0.5f;
                object->flags10C = 0x01040100;
                object->valueB4 = 176.0f;
            }
        }
        script->state91++;
        break;
    case 1:
        if (entity != NULL && (!(entity->flags8C & 1) || entity->kind94 != 0x56)) {
            spawned = fn_800F4758(&def);
            if (spawned != NULL) {
                spawned->transform.position.x = entity->vector19C.x;
                spawned->transform.position.y = entity->vector19C.y;
                spawned->transform.position.z = entity->vector19C.z;
                script->state91++;
            }
        }
        /* fallthrough */
    case 2:
        script->timerA4 += delta;
        if (script->timerA4 > 240.0f) {
            position.x = 400.0f;
            position.y = 9350.0f;
            position.z = 2250.0f;
            if (fn_8009F844(0x7E) == NULL) {
                fn_8014CF18(&position, 2, 0.0f, 20.0f, -15.0f);
                script->timerA4 = 0.0f;
            }
        }
        for (i = 0; i < GAME_VIEW->entityCount38; i++) {
            entity = &GAME_VIEW->entities4[i];
            if ((lbl_803381B0->flagsAA4 & 0x40000000) && (entity->flags8C & 1) && entity->kind94 == 0x7E
                && fn_80189E50(3, &entity->vector19C) && entity->flag7D0 == 1) {
                entity->timerB0 = 0.0f;
            }
        }
        entity = fn_8009F844(0x7E);
        if (entity != NULL && entity->flag7D0 != 1 && fn_80189E50(4, &entity->vector19C)) {
            entity->flag7D0 = 1;
            entity->flags7A8 |= 0x200;
            object = fn_800C503C(0x104, 0, entity->value84, 0);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position.y = 40.0f;
                object->position.z = -30.0f;
                if (entity->state95 == 2) {
                    object->value238 = 20.0f;
                } else {
                    object->value238 = 5.0f;
                }
                object->value10B = 8;
                object->valueD4 = -1;
            }
            entity->objectFE0 = object;
        }
        if (GAME_VIEW->flags11C & 0x8000) {
            fn_8018B180(1, 1);
        }
        break;
    }
}
