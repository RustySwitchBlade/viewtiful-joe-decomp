#include "game.h"
#include "game_entity.h"

/* The controller object this function steps; only the fields it touches are named. */
typedef struct Scene {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *entityD8;
} Scene;

/* A word of GameEntity that game_entity.h does not name. */
typedef struct EntityWords {
    u8 pad0[0x1B4];
    f32 value1B4;
} EntityWords;
#define ENTITY_WORDS(entity) ((EntityWords *)(entity))

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
void fn_8010F5F8(GameEntity *);
s32 fn_8012A2E8(s32, s32, s32);
void fn_8012A478(void);
s32 fn_80154844(void);
void fn_8018A344(s32, s32);

/* State 0 waits for fn_80154844 to return 0. State 1 counts to 120, then spawns an entity at the player's z plus
   700, sets both of them up and moves kind90 on to 1. */
void fn_8015202C(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    f32 frameStep = lbl_803381B0->value52484;
    GameEntity *spawned;

    switch (e->state91) {
    case 0:
        if (fn_80154844() == 0) {
            e->state91++;
        }
        break;
    case 1:
        e->timerA4 += frameStep;
        if (e->timerA4 > 120.0f) {
            spawned = fn_8009F3C4(-1, 0x6B707, 0xBE, 0, 0xFF, -2.2f, 0.0f, 250.0f, player->position184.z + 700.0f,
                                  0x100201, 0xFF, 0);
            e->entityD8 = spawned;
            if (spawned) {
                fn_800FE8D8(spawned, 6, 0, 0, 0);
                spawned->position184.x = 640.0f;
                spawned->transform.position.x = 640.0f;
                ENTITY_WORDS(spawned)->value1B4 = 640.0f;
                spawned->value25C = 640.0f;
                spawned->value190 = 0.29f;
                spawned->flags7A8 &= ~1;
                fn_8012A2E8(0, 0x320, 0);
                fn_8012A478();
                player->flags7A8 |= 1;
                player->position184.x = 0.0f;
                fn_800F93A4(player, 0x5B, 0, 0, 0);
                fn_8018A344(1, 3);
                fn_8009FEC0(0xBE, 3, 6);
                fn_8009FEC0(8, 4, 6);
                fn_800A0094(0x295, 6);
                lbl_803381B0->flagsA78 &= ~0x00100000;
                player->position184.y = 760.0f;
                player->flags7A8 |= 0x20;
                fn_8010F5F8(player);
                e->timerA4 = 0.0f;
                e->state91 = 0;
                e->kind90 = 1;
            }
        }
        break;
    }
}
