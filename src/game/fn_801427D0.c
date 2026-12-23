#include "game.h"

void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8012A1C0(s32);

/* The stage-script controller's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xA0 - 0x93];
    s16 timerA0;
    u8 padA2[0xA4 - 0xA2];
    f32 heightA4;
    u8 padA8[0xCD - 0xA8];
    u8 stateCD;
} Script;

/* The fields of the game work area this function uses. */
typedef struct GameView {
    u8 pad0[0xA98];
    u32 flagsA98;
    u8 padA9C[0x1B00 - 0xA9C];
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B28 - 0x1B0C];
    f32 value1B28;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

/* Eight steps of a stage script that moves the player, counted by stateCD. Step 0 waits for state92 to pass 2, steps 2
   to 6 change the player's position184.y or value7EC, step 5 also sets the camera's position from the player's,
   and step 7 advances state91. */
void fn_801427D0(Script *c) {
    GameEntity *player = &lbl_802C6280;

    switch (c->stateCD) {
    case 0:
        if (c->state92 > 2) {
            c->stateCD++;
        }
        break;
    case 1:
        fn_800F93A4(player, 0x30, 0, 1, 0);
        fn_8012A1C0(0);
        c->stateCD++;
        break;
    case 2:
        player->position184.y += 30.0f;
        if (player->position184.y > 50.0f) {
            c->stateCD++;
        }
        break;
    case 3:
        player->value7EC = 40.0f;
        c->stateCD++;
        break;
    case 4:
        if (player->value7EC < 0.0f) {
            fn_800F93A4(player, 7, 0, 0, 8);
            c->timerA0 = 10;
            c->heightA4 = player->transform.position.y;
            c->stateCD++;
        }
        player->value7EC += 1.2f;
        break;
    case 5:
        GAME->flagsA98 |= 0x100;
        GAME->value1B28 -= 2.5f;
        player->value7EC = 1.8f;
        if (--c->timerA0 < 0) {
            GAME->cameraPos1B00.x = player->transform.position.x - 100.0f;
            GAME->cameraPos1B00.y = player->transform.position.y + 120.0f;
            GAME->cameraPos1B00.z = player->transform.position.z;
            c->timerA0 = 60;
            c->stateCD++;
        }
        break;
    case 6:
        c->timerA0--;
        player->value7EC = 1.8f;
        if (c->timerA0 < 0) {
            fn_800F93A4(player, 9, 0, 0, 8);
            c->timerA0 = 8;
            c->stateCD++;
        }
        break;
    case 7:
        if (--c->timerA0 < 0) {
            fn_800F93A4(player, 0, 0, 0, 8);
            c->state91++;
        }
        break;
    }
}
