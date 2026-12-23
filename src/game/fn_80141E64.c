#include "game.h"

void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
s32 fn_8004D6D4(GameEntity *, u32, s32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F8A4(s32, s32);
void fn_8009FC30(s32, u32, s32);
void fn_800A00E0(s32, u8, u8, u8, u8);
void fn_800FE8C0(void *, s32, s32);
s32 fn_80129D10(s32, s32);

typedef struct Controller {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA0 - 0x92];
    s16 timerA0;
    u8 padA2[0xD8 - 0xA2];
    GameEntity *entityD8;
    GameEntity *entityDC;
} Controller;

/* The fields of the game work area this function uses. */
typedef struct GameView {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0x1AF4 - 0x11C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
} GameView;

#define GAME ((GameView *)lbl_803381B0)
#define LINK250(entity) ((GameEntity *)(entity)->unk250)

/* A script stepped by the controller's state91. It sets the camera words from the object that entity 0x27/0
   links to, counts timerA0 down from 30, and spawns one entity at the z of the object linked to by each of
   0x27/0 and 0x27/1. The last state moves the first spawned entity along z and counts its value7EC up. */
void fn_80141E64(Controller *c) {
    GameEntity *entity;

    switch (c->state91) {
    case 0:
        entity = fn_8009F8A4(0x27, 0);
        if (entity != NULL) {
            fn_800050EC(0, 0, 0);
            GAME->cameraTarget1AF4 = LINK250(entity)->vector19C;
            GAME->cameraTarget1AF4.y += 250.0f;
            GAME->cameraPos1B00 = LINK250(entity)->vector19C;
            GAME->cameraPos1B00.y += 400.0f;
            GAME->cameraPos1B00.z += 300.0f;
            GAME->value1B24 = 450.0f;
            c->timerA0 = 30;
            c->state91++;
        }
        break;
    case 1:
        if (--c->timerA0 < 0) {
            GAME->flags118 |= 0x8000;
            fn_80129D10(1, 0xD);
            fn_80005378(2, 5, 20.0f);
            c->state91++;
        }
        break;
    case 2:
        entity = fn_8009F8A4(0x27, 0);
        if (entity != NULL) {
            entity = fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0xFF, 0.0f, 0.0f, 120.0f, LINK250(entity)->position184.z,
                                 0x100201, 0xFF, 0);
            if (entity != NULL) {
                fn_800FE8C0(entity, 6, 0);
                fn_8004D6D4(entity, 0x80000002, 0, 0, 0);
                entity->value7EC = 25.0f;
                entity->flags8C &= ~0x2000;
                c->entityD8 = entity;
                c->state91++;
            }
        }
        /* fall through */
    case 3:
        entity = fn_8009F8A4(0x27, 1);
        if (entity != NULL) {
            entity = fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0xFF, 0.0f, 0.0f, 240.0f, LINK250(entity)->position184.z,
                                 0x100201, 0xFF, 0);
            if (entity != NULL) {
                fn_800FE8C0(entity, 6, 0);
                c->entityDC = entity;
                c->state91++;
            }
        }
        break;
    case 4:
        entity = c->entityD8;
        if (entity != NULL) {
            if (entity->value7EC < 0.0f) {
                fn_800FE8C0(entity, 1, 0);
                entity->flags8C |= 0x2000;
                fn_800FE8C0(c, 2, 0);
                fn_800A00E0(entity->state94, entity->kind90, entity->state91, entity->state92, entity->state93);
                fn_8009FC30(entity->state94, entity->flags8C, 1);
            }
            entity->value7EC += 1.0f;
            entity->position184.z += 3.0f;
        }
        break;
    }
}
