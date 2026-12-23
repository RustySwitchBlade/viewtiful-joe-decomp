#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA4 - 0x91];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *entityD8;
    GameEntity *entityDC;
    u8 padE0[0x204 - 0xE0];
    s32 value204;
} Ctl;

/* Fields of the game's work area that game.h doesn't name. */
typedef struct {
    u8 pad0[0x160];
    s8 value160;
    u8 pad161[0x1AF8 - 0x161];
    f32 cameraTargetY1AF8;
} GameView8014BE5C;

#define GAME_VIEW ((GameView8014BE5C *)lbl_803381B0)

extern GameEntity lbl_802C6280;

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
GameEntity *fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
GameEntity *fn_8011C894(s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_8009FEC0(s32, s32, s32);
void fn_800EA618(void *, GameEntity *, int);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* A controller that steps through state90. State 0 creates entityD8 when there is none, state 1 waits for its kind90 to
   be 2, state 2 starts timerA4 and states 3 and 4 count it down. State 5 waits for the player's value7EC to fall below
   0, and state 8 ends the controller. Each call ends by setting alpha277 to 0x80 in the entityD8 it started with, or
   in the new entityDC when state 1 creates one, unless state 1 returns early. */
void fn_8014BE5C(Ctl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity = e->entityD8;
    GameEntity *other;
    int kind;

    switch (e->state90) {
    case 0:
        if (entity == NULL) {
            e->entityD8 = fn_8009F3C4(-1, 0x1016B707, 0x33, 0, 1, 3.1415927f, 8.0f, 2870.0f, 3845.0f, 0x1000202, 0xFF, 0);
            if (e->entityD8 == NULL) {
                break;
            }
        }
        other = fn_8011C894(0x2DE);
        if (other != NULL) {
            other->flags8C |= 4;
        }
        other = fn_8011C894(0x2C4);
        if (other != NULL) {
            other->flags8C &= ~4;
        }
        e->state90++;
        break;
    case 1:
        if (entity->kind90 == 2) {
            e->value204 = 1;
        }
        if (e->value204 == 1) {
            if (lbl_803381B0->flagsA70 & 0x8000000) {
                fn_8019CF9C(e);
                return;
            }
            fn_8018A344(1, 3);
            fn_8009FEC0(0x33, 3, 6);
            fn_8009FEC0(0x32, 3, 6);
            fn_8009FEC0(0xE7, 4, 6);
            fn_8009FEC0(0x2B, 4, 6);
            fn_8009FEC0(0x2A, 4, 6);
            fn_8009FEC0(0x77, 4, 6);
            fn_8009FEC0(3, 4, 6);
            fn_8009FEC0(7, 4, 6);
            fn_8009FEC0(9, 4, 6);
            if (GAME_VIEW->value160 == 7) {
                kind = 7;
            } else if (GAME_VIEW->value160 == 8) {
                kind = 3;
            } else {
                kind = 9;
            }
            entity = fn_800F47C8(-1, 7, kind, 0, 0xFF, 0.0f, 0.0f, -100.0f, 0.0f, 0x202, player->group794);
            if (entity != NULL) {
                fn_800EA618(&entity->unk250, player, 1);
                e->entityDC = entity;
            }
            e->state90++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(981.0f, 3186.0f, 1767.0f, -0.62f, 4.71f, 320.0f);
        if (lbl_803381B0->flagsA90 & 0x80000) {
            lbl_803381B0->flagsA80 |= 0x2000000;
            e->timerA4 = 10.0f;
            fn_800F93A4(player, 0x30, 0, 0x80000001, 0);
        } else {
            e->timerA4 = 10.0f;
        }
        e->state90++;
        break;
    case 3:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            fn_800FE8C0(entity, 3, 0);
            fn_80129D10(1, 6);
            if (lbl_803381B0->flagsA90 & 0x80000) {
                e->timerA4 = 5.0f;
            } else {
                e->timerA4 = 30.0f;
            }
            fn_80005378(2, 0x1E, 20.0f);
            e->state90++;
        }
        break;
    case 4:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            if (lbl_803381B0->flagsA90 & 0x80000) {
                lbl_803381B0->flagsA80 &= ~0x2000000;
                player->value7EC = 50.0f;
                e->state90++;
            } else {
                e->state90 = 8;
            }
        }
        break;
    case 5:
        if (player->transform.position.y > 3186.0f) {
            GAME_VIEW->cameraTargetY1AF8 = player->transform.position.y;
        }
        if (player->value7EC < 0.0f) {
            e->state90 = 8;
        }
        break;
    case 8:
        fn_8018A744(e, 1);
        fn_800FE8C0(player, 1, 0xF);
        fn_8019CF9C(e);
        break;
    }
    if (entity != NULL) {
        entity->alpha277 = 0x80;
    }
}
