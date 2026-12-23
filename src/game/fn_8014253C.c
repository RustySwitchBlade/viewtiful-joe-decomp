#include "game.h"

void fn_800050EC(s32, s32, s32);
GameEntity *fn_800F4A14(s32, s32);
void fn_8012A368(s32);

/* The stage-script controller's own fields. */
typedef struct Scene {
    u8 pad0[0x92];
    u8 step92;
    u8 pad93[0x9E - 0x93];
    s16 timer9E;
    u8 padA0[0xCC - 0xA0];
    u8 stateCC;
    u8 stateCD;
} Scene;

/* The fields of the game work area this function uses. */
typedef struct GameView {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0x1AF4 - 0xA7C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    f32 angle1B0C;
    f32 angle1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0x1C00 - 0x1B28];
    f32 value1C00;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

/* Four steps of a stage script, counted by step92. Step 0 sets the camera's target and position from the entity
   that fn_800F4A14(0x26, 0) returns, step 1 moves both by a fixed amount per call, and step 3 sets the target from
   the player's position. */
void fn_8014253C(Scene *c) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;

    switch (c->step92) {
    case 0:
        fn_800050EC(0, 0, 0);
        entity = fn_800F4A14(0x26, 0);
        if (entity != NULL) {
            entity->angle194 += 0.78539819f;
            GAME->cameraTarget1AF4 = entity->vector19C;
            GAME->cameraTarget1AF4.y = 580.0f;
            GAME->cameraPos1B00 = entity->vector19C;
            GAME->cameraPos1B00.y = 720.0f;
            GAME->cameraPos1B00.x -= 500.0f;
            GAME->value1B24 = 1040.0f;
            if (c->stateCC > 3) {
                c->timer9E = 80;
                c->step92++;
            }
        }
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        GAME->angle1B10 += 0.0122173047f;
        GAME->cameraTarget1AF4.y -= 7.0f;
        GAME->cameraPos1B00.x += 4.0f;
        GAME->cameraPos1B00.y -= 7.0f;
        GAME->value1B24 -= 8.0f;
        if (--c->timer9E == 1) {
            entity = fn_800F4A14(0x26, 0);
            if (entity != NULL) {
                entity->state91 = 1;
                fn_8012A368(0);
            }
        }
        if (c->timer9E < 0) {
            fn_8012A368(0);
            c->timer9E = 100;
            c->step92++;
        }
        break;
    case 2:
        if (--c->timer9E < 0) {
            entity = fn_800F4A14(0x26, 0);
            if (entity != NULL) {
                entity->state91 = 2;
                entity->state92 = 0;
            }
            c->timer9E = 20;
            c->step92++;
        }
        break;
    case 3:
        if (c->stateCD > 1) {
            GAME->value1C00 = 0.1f;
            GAME->flagsA78 |= 0x8000000;
            GAME->angle1B10 = 4.71238899f;
            GAME->cameraTarget1AF4.x = player->transform.position.x;
            GAME->cameraTarget1AF4.y = player->transform.position.y + 80.0f;
            GAME->cameraTarget1AF4.z = player->transform.position.z;
        }
        break;
    }
}
