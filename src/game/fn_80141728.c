#include "game.h"

void fn_800050EC(s32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
GameEntity *fn_8009F8A4(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_8012A368(s32);
s32 fn_8012A4B0(void);

typedef struct Controller {
    u8 pad0[0x90];
    union {
        u32 word;
        struct {
            u8 kind90, state91, state92, state93;
        } bytes;
    } id;
    u8 pad94[0xA0 - 0x94];
    s16 timerA0;
    s16 countA2;
    u8 padA4[0xA8 - 0xA4];
    f32 valueA8;
} Controller;

/* The fields of the game work area this function uses. */
typedef struct GameView {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0xA78 - 0x11C];
    u32 flagsA78;
    u8 padA7C[0xC78 - 0xA7C];
    GameEntity *entityListC78;
    u8 padC7C[0x1AF4 - 0xC7C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 value1BFC;
} GameView;

#define GAME ((GameView *)lbl_803381B0)
#define LINK250(entity) ((GameEntity *)(entity)->unk250)

/* A script stepped by the controller's state92. It spawns two entities with id 0x27, sets the camera
   words, and then spawns further entities at the z of the objects those two link to. */
void fn_80141728(Controller *c) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;
    GameEntity *spawned;

    /* Reading the byte out of the word keeps case 7 loading state92 again, as the original does. */
    switch ((u8)(c->id.word >> 8)) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        c->id.bytes.state92++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 1, 10);
            c->id.bytes.state92++;
        }
        break;
    case 2:
        if (fn_8012A4B0()) {
            fn_8012A368(1);
            entity = fn_8009F3C4(-1, 0x40007, 0x27, 0, 0xFF, 0.0f, 0.0f, 0.0f, 9800.0f, 0x202, 0xFF, 0);
            if (entity != NULL) {
                entity->offset268.z = 20.0f;
                fn_800FE8C0(entity, 1, 1);
                c->id.bytes.state92++;
            }
            GAME->flagsA78 |= 0x8000000;
            GAME->value1BFC = 0.3f;
            fn_800050EC(0, 0, 1);
            GAME->cameraTarget1AF4 = player->vector19C;
            GAME->cameraTarget1AF4.y = 100.0f;
            GAME->cameraPos1B00 = player->vector19C;
            GAME->cameraPos1B00.y = 100.0f;
            GAME->cameraPos1B00.z += 280.0f;
            GAME->value1B24 = 260.0f;
        }
        break;
    case 3:
        entity = fn_8009F8A4(0x27, 0);
        if (entity != NULL && player->position184.z - LINK250(entity)->position184.z < 1000.0f) {
            c->timerA0 = 40;
            fn_800FE8C0(entity, 1, 2);
            c->id.bytes.state92++;
        }
        break;
    case 4:
        if (--c->timerA0 < 0) {
            entity = fn_8009F3C4(-1, 0x40007, 0x27, 1, 0xFF, 3.1415927f, 0.0f, 0.0f, 13800.0f, 0x202, 0xFF, 0);
            if (entity != NULL) {
                entity->offset268.z = 20.0f;
                fn_800FE8C0(entity, 1, 1);
                c->id.bytes.state92++;
                GAME->cameraPos1B00.z = player->vector19C.z - 290.0f;
                GAME->value1B24 = 250.0f;
            }
        }
        break;
    case 5:
        entity = fn_8009F8A4(0x27, 1);
        if (entity != NULL && player->position184.z - LINK250(entity)->position184.z > -1000.0f) {
            fn_800FE8C0(entity, 1, 2);
            c->id.bytes.state92++;
        }
        break;
    case 6:
        entity = fn_8009F8A4(0x27, 1);
        if (entity != NULL && entity->state91 == 0) {
            GAME->flags118 |= 0x8000;
            c->id.bytes.state92++;
        }
        break;
    case 7:
        c->timerA0 = 10;
        c->id.bytes.state92++;
        break;
    case 8:
        if (--c->timerA0 < 0) {
            for (entity = GAME->entityListC78; entity != NULL; entity = entity->next784) {
                if (entity->state94 == 0x27 && entity->state95 == 1) {
                    spawned = fn_8009F3C4(-1, 0x6B707, 0, 0, 0xFF, 3.1415927f, 0.0f, 120.0f,
                                          LINK250(entity)->position184.z, 0x100201, 0xFF, 0);
                    if (spawned != NULL) {
                        spawned->flags8C &= ~0x2000;
                        fn_800FE8D8(spawned, 1, 1, 4, 0);
                        c->timerA0 = 9;
                        if (c->countA2 > 2) {
                            spawned->flags790 &= ~0x200;
                        }
                    }
                    c->countA2++;
                }
                if (c->valueA8 < 2.0f && entity->state94 == 0x27 && entity->state95 == 0) {
                    spawned = fn_8009F3C4(-1, 0x6B707, 0, 0, 0xFF, 0.0f, 0.0f, 200.0f,
                                          LINK250(entity)->position184.z, 0x100201, 0xFF, 0);
                    if (spawned != NULL) {
                        spawned->value7EC = 15.0f;
                        c->valueA8 += 1.0f;
                    }
                }
                if (entity->state94 == 0 && !(entity->flags790 & 0x200)) {
                    if (entity->value7EC < 0.0f) {
                        entity->flags8C |= 0x2000;
                    }
                    entity->position184.z -= 4.0f;
                }
            }
        }
        for (entity = GAME->entityListC78; entity != NULL; entity = entity->next784) {
            if (entity->state94 == 0) {
                if (entity->value7EC < 0.0f) {
                    entity->flags8C |= 0x2000;
                }
                entity->position184.z -= 4.0f;
            }
        }
        if (c->countA2 > 2) {
            c->id.bytes.state92++;
            fn_800FE8C0(c, 2, 0);
        }
        break;
    }
}
