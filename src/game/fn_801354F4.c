#include "game.h"

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xCD - 0x9E];
    u8 stateCD;
    u8 stateCE;
} Ctl;

/* The words of Game this function touches; game.h names only some of them. */
typedef struct {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0xA90 - 0xA7C];
    u32 flagsA90;
    u8 padA94[0xAB0 - 0xA94];
    u32 flagsAB0;
    u8 padAB4[0x1AF4 - 0xAB4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    u8 pad1B28[4];
    f32 value1B2C;
    f32 value1B30;
    u8 pad1B34[0x1BFC - 0x1B34];
    f32 value1BFC;
    f32 value1C00;
} Work;
#define WORK ((Work *)lbl_803381B0)

/* The 0x2C-byte record fn_8009F350 spawns from. */
typedef struct {
    s32 value0;
    s32 type4;
    s16 value8;
    s16 valueA;
    s32 valueC;
    f32 rotationY;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

void fn_80003480(void);
void fn_80003B90(void);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
GameEntity *fn_8009F350(SpawnDef *);
GameEntity *fn_8009F844(s32);
GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
GameEntity *fn_800F49B4(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);

/* A state machine on stateCE, run by fn_801353CC. State 1 counts timer9C down and aims the camera below entity 0x3F;
   state 2 moves the camera by that entity's vector19C; state 3 sets fixed camera values until bit 0x01000000 of flagsAB0
   is set, then goes on to state 4. State 4, which state 3 runs into, puts entity 0x74 150 above entity 0x3F. */
void fn_801354F4(Ctl *ctl)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;
    GameEntity *other;

    WORK->flagsA78 |= 0x08000000;
    WORK->value1BFC = 0.5f;
    WORK->value1C00 = 0.01f;
    switch (ctl->stateCE) {
    case 0:
        break;
    case 1:
        if (--ctl->timer9C < 0) {
            ctl->stateCE++;
        }
        entity = fn_8009F844(0x3F);
        if (entity != NULL) {
            fn_80004FF8(3240.0f, -1168.0f, 7270.0f, 0.15f, 4.71f, 400.0f);
            WORK->cameraTarget1AF4 = entity->vector19C;
            WORK->cameraTarget1AF4.y = entity->vector19C.y - 100.0f;
            fn_800050EC(0, 0, 1);
        }
        break;
    case 2:
        ctl->timer9C++;
        entity = fn_8009F844(0x3F);
        if (entity != NULL) {
            fn_80003480();
            WORK->cameraTarget1AF4.x += entity->vector19C.x;
            WORK->cameraTarget1AF4.y += entity->vector19C.y - 200.0f;
            WORK->cameraTarget1AF4.z += entity->vector19C.z;
            WORK->cameraPos1B00.x += entity->vector19C.x;
            WORK->cameraPos1B00.y = -1000 - ctl->timer9C;
            WORK->cameraPos1B00.z += entity->vector19C.z;
            fn_800050EC(0, 0, 1);
        }
        break;
    case 3:
        entity = fn_8009F844(0x3F);
        if (entity != NULL) {
            entity->angle194 = -0.5235988f;
            if (fn_800F49B4(0x2F) != NULL) {
                ctl->timer9C++;
                WORK->cameraTarget1AF4.y = 150.0f;
                WORK->cameraPos1B00.y = 150.0f;
                WORK->value1B24 = 500.0f;
                WORK->value1B30 = 10.0f;
                if (player->angle194 < 1.5707964f) {
                    WORK->value1B2C = 250.0f;
                } else {
                    WORK->value1B2C = -250.0f;
                }
                if (WORK->flagsAB0 & 0x01000000) {
                    WORK->flagsA90 |= 0x08000000;
                    entity->angle194 = -0.2617994f;
                    fn_80005108(0, 1);
                    WORK->value1BFC = 0.8f;
                    WORK->value1C00 = 0.8f;
                    ctl->stateCE++;
                    WORK->flagsA78 &= ~0x1A000000;
                    WORK->value1BFC = 1.0f;
                    WORK->value1C00 = 1.0f;
                    fn_80003B90();
                    fn_800050EC(0, 2, 1);
                    fn_80005108(0, 1);
                }
            }
        }
        /* fall through */
    case 4:
        if (WORK->flagsA90 & 0x08000000) {
            WORK->flagsA78 &= ~0x08000000;
            WORK->value1BFC = 1.0f;
            WORK->value1C00 = 1.0f;
        }
        entity = fn_8009F844(0x3F);
        other = fn_800F49B4(0x74);
        if (entity != NULL && other != NULL) {
            entity->flags8C &= ~0x1000;
            other->position184 = entity->position184;
            other->position184.y += 150.0f;
            other->angle194 = -1.5707964f;
        }
        break;
    }
}

/* A state machine on stateCD, run by fn_801353CC. State 0 calls fn_800F93A4 on the player entity; state 1 copies the
   player's f32 at 0x1BC to its z position and, once that is below entity 0x2F's, steps state91, stateCE and stateCD. */
void fn_801358C0(Ctl *ctl)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;

    switch (ctl->stateCD) {
    case 0:
        fn_800F93A4(player, 0, 0, 1, 5);
        ctl->stateCD++;
        break;
    case 1:
        player->position184.z = *(f32 *)((u8 *)player + 0x1BC);
        entity = fn_800F49B4(0x2F);
        if (entity != NULL && player->position184.z < entity->position184.z) {
            ctl->state91++;
            ctl->stateCE++;
            ctl->stateCD++;
        }
        break;
    }
}

/* A state machine on state92, run by fn_801353CC. State 0 spawns entity 0x3F, sets timer9C and steps stateCE;
   state 1 creates entity 0x2F at entity 0x3F's position; state 2 waits for entity 0x3F's state7E7 to be 0 and sets its
   state91. In every state, entity 0x2F is then put at entity 0x3F's position, 800 further in z and 100 in x. */
void fn_8013597C(Ctl *ctl)
{
    SpawnDef def = { -1, 0x1016B707, 0, 0x3F, 0, 0.0f, 0xFF, { 0.0f, 500.0f, 14700.0f }, 0x202, 0xFF };
    GameEntity *actor;
    GameEntity *other;

    switch (ctl->state92) {
    case 0:
        actor = fn_8009F350(&def);
        if (actor != NULL) {
            ctl->timer9C = 120;
            ctl->stateCE++;
            actor->state91 = 6;
            actor->flags7E8 = 0x80000000;
            actor->referenceY = -1000.0f;
            ctl->state92++;
        }
        break;
    case 1:
        actor = fn_8009F844(0x3F);
        if (actor != NULL) {
            other = fn_800F47C8(-1, 0x40003, 0x2F, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
            if (other != NULL) {
                other->position184 = actor->position184;
                ctl->state92++;
            }
        }
        break;
    case 2:
        actor = fn_8009F844(0x3F);
        if (actor != NULL && actor->state7E7 == 0) {
            actor->state91 = 1;
            ctl->state92++;
        }
        break;
    }

    actor = fn_8009F844(0x3F);
    if (actor != NULL) {
        other = fn_800F49B4(0x2F);
        if (other != NULL) {
            other->position184 = actor->position184;
            other->position184.z += 800.0f;
            other->position184.x += 100.0f;
        }
    }
}
