#include "game.h"

/* An 0x1270-byte entry of the array at Game+4; only the field used here is named. */
typedef struct ListEntity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x1270 - 0x90];
} ListEntity;

/* Partial view of the area lbl_803381B0 points at; game.h does not name entities4,
   cameraTarget1AF4 or cameraPos1B00. */
typedef struct CameraWork {
    u8 pad0[4];
    ListEntity *entities4;
    u8 pad8[0xA78 - 8];
    u32 flagsA78;
    u8 padA7C[0xC78 - 0xA7C];
    GameEntity *entityListC78;
    u8 padC7C[0x1AF4 - 0xC7C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1BFC - 0x1B0C];
    f32 value1BFC;
    f32 value1C00;
} CameraWork;

/* The controller's own fields. */
typedef struct Ctl {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    u16 timer9C;
    s16 index9E;
    s16 countA0;
    s16 countA2;
    u8 padA4[0xCD - 0xA4];
    u8 flagCD;
    u8 stateCE;
} Ctl;

#define CAMERA ((CameraWork *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
GameEntity *fn_8009F844(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800F93A4(void *, s32, s32, s32, s32);

/* Sets the camera words of Game by stateCE: the target from an entity's vector19C, and in states 1, 2 and 5 the
   position from the player's. States 1 and 3 step to the next state. */
void fn_801343AC(Ctl *e)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;

    CAMERA->value1C00 = CAMERA->value1BFC = 0.5f;
    CAMERA->flagsA78 |= 0x08000000;
    switch (e->stateCE) {
    case 0:
        break;
    case 1:
        if (--e->timer9C & 0x8000) {
            entity = fn_8009F844(0x1D);
            if (entity != NULL) {
                fn_800E28FC(0x14000000, 0xFF, 0, 10, 0);
                fn_800050EC(0, 0, 0);
                CAMERA->cameraTarget1AF4.x = entity->vector19C.x + 0.0f;
                CAMERA->cameraTarget1AF4.y = entity->vector19C.y + 200.0f - 200.0f;
                CAMERA->cameraTarget1AF4.z = entity->vector19C.z + 0.0f;
                CAMERA->cameraPos1B00.x = player->vector19C.x + 0.0f + 400.0f;
                CAMERA->cameraPos1B00.y = player->vector19C.y + 200.0f;
                CAMERA->cameraPos1B00.z = player->vector19C.z + 0.0f;
                e->stateCE++;
            }
        }
        break;
    case 2:
        if (e->countA0 > 60) {
            entity = fn_8009F844(0x1D);
            if (entity != NULL) {
                CAMERA->value1C00 = 0.2f;
                fn_800050EC(0, 0, 1);
                CAMERA->cameraTarget1AF4.x = entity->vector19C.x + 0.0f;
                CAMERA->cameraTarget1AF4.y = entity->vector19C.y + 200.0f - 200.0f;
                CAMERA->cameraTarget1AF4.z = entity->vector19C.z + 0.0f;
                CAMERA->cameraPos1B00.x = player->vector19C.x + 0.0f + 400.0f;
                CAMERA->cameraPos1B00.y = player->vector19C.y + 200.0f - e->countA2 / 3;
                CAMERA->cameraPos1B00.z = player->vector19C.z + 0.0f - e->countA2;
                e->countA2 += 2;
            }
        }
        break;
    case 3:
        entity = fn_8009F844(0x1D);
        if (entity != NULL) {
            CAMERA->value1C00 = 1.0f;
            CAMERA->cameraTarget1AF4.x = entity->vector19C.x + 0.0f;
            CAMERA->cameraTarget1AF4.y = entity->vector19C.y + 200.0f + 200.0f;
            CAMERA->cameraTarget1AF4.z = entity->vector19C.z + 0.0f;
            e->stateCE++;
        }
        break;
    case 4:
        entity = fn_8009F844(9);
        if (entity != NULL) {
            fn_800050EC(0, 0, 1);
            CAMERA->value1C00 = 1.0f;
            CAMERA->cameraTarget1AF4.x = entity->vector19C.x + 0.0f;
            CAMERA->cameraTarget1AF4.y = entity->vector19C.y + 200.0f;
            CAMERA->cameraTarget1AF4.z = entity->vector19C.z + 0.0f;
        }
        break;
    case 5:
        for (entity = CAMERA->entityListC78; entity != NULL; entity = entity->next784) {
            if (entity->state94 == 9 && entity->state95 == 1) {
                CAMERA->cameraTarget1AF4.x = entity->vector19C.x + 0.0f;
                CAMERA->cameraTarget1AF4.y = entity->vector19C.y + 200.0f;
                CAMERA->cameraTarget1AF4.z = entity->vector19C.z + 0.0f;
                CAMERA->cameraPos1B00.x = player->vector19C.x + 0.0f + 200.0f;
                CAMERA->cameraPos1B00.y = player->vector19C.y + 200.0f;
                CAMERA->cameraPos1B00.z = player->vector19C.z + 0.0f;
            }
        }
        break;
    }
}

/* Calls fn_800F93A4 for the player once. */
void fn_80134770(Ctl *e)
{
    GameEntity *player = &lbl_802C6280;

    if (e->flagCD == 0) {
        fn_800F93A4(player, 0, 0, 1, 5);
        e->flagCD++;
    }
}

/* Runs the spawns by state92: state 0 creates an entity and flags the listed ones with state94 0x1B whose y differs from
   referenceY, state 1 waits until the entity fn_8009F844 finds is 160 above its referenceY, states 2 and 3 each create
   one more after countA0 runs out, and state 4 then steps state91. States 0, 1 and 3 also step stateCE, which
   fn_801343AC reads. */
void fn_801347CC(Ctl *e)
{
    GameEntity *entity = CAMERA->entityListC78;
    GameEntity *found;

    switch (e->state92) {
    case 0:
        if (fn_8009F3C4(-1, 0x36B707, 0x1D, 0, 0, 0.0f, 0.0f, 1000.0f, 7620.0f, 0x202, 0xFF, 0) != NULL) {
            while (entity != NULL) {
                if (entity->state94 == 0x1B && entity->position184.y != entity->referenceY) {
                    entity->flags7A8 |= 0x80000000;
                }
                entity = entity->next784;
            }
            fn_800E28FC(0x14000000, 0, 0xFF, 11, 0);
            e->timer9C = 10;
            e->stateCE++;
            e->countA0 = 180;
            e->state92++;
        }
        break;
    case 1:
        found = fn_8009F844(0x1D);
        if (found != NULL && found->transform.position.y == found->referenceY + 160.0f) {
            e->countA0 = 60;
            e->state92++;
            e->stateCE++;
        }
        break;
    case 2:
        if (--e->countA0 & 0x8000) {
            found = fn_8009F3C4(-1, 0x6A707, 9, 0, 0, 3.1415927f, 0.0f, 700.0f, 7850.0f, 0x100201, 0xFF, 0);
            if (found != NULL) {
                e->index9E = found->flags98;
                e->countA0 = 80;
                e->state92++;
            }
        }
        break;
    case 3:
        if (--e->countA0 & 0x8000) {
            CAMERA->entities4[e->index9E].flags8C |= 0x1000;
            fn_8009F3C4(-1, 0x6B707, 9, 1, 0, 3.1415927f, 0.0f, 400.0f, 6650.0f, 0x100201, 0xFF, 0);
            e->countA0 = 80;
            e->state92++;
            e->stateCE++;
        }
        break;
    case 4:
        if (--e->countA0 & 0x8000) {
            e->state91++;
        }
        break;
    }
}
