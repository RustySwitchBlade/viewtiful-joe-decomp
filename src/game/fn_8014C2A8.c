#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA4 - 0x91];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *entityD8;
} Ctl;

/* The object a HitInfo points to. */
typedef struct {
    u8 pad0[0x5C];
    u32 flags5C;
} HitSource;

/* The part of an entity at 0x5E8. */
typedef struct {
    u8 pad0[0xC0];
    HitSource *sourceC0;
} HitInfo;

/* A field of the game's work area that game.h doesn't name. */
typedef struct {
    u8 pad0[0x1AF8];
    f32 cameraTargetY1AF8;
} GameView8014C2A8;

#define GAME_VIEW ((GameView8014C2A8 *)lbl_803381B0)

extern GameEntity lbl_802C6280;

GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_8009FEC0(s32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* A controller that steps through state90. State 0 creates entityD8 when there is none, state 1 waits for flag 1 of the
   object in the entity's hit part, and state 2 starts timerA4, which states 3 and 4 count down. State 5 waits for the
   player's y to equal referenceY, states 6 and 7 run the timer again, and state 8 ends the controller. */
void fn_8014C2A8(Ctl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity = e->entityD8;
    HitInfo *hit;

    switch (e->state90) {
    case 0:
        if (entity == NULL) {
            e->entityD8 = fn_8009F3C4(-1, 0x1016B707, 0x34, 0x80, 1, 3.1415927f, 5.0f, 2870.0f, 2828.0f, 0x1000202, 0xFF, 0);
            if (e->entityD8 == NULL) {
                break;
            }
        }
        e->state90++;
        break;
    case 1:
        fn_800FE8C0(entity, 1, 0);
        hit = (HitInfo *)((u8 *)entity + 0x5E8);
        if (hit != NULL && hit->sourceC0 != NULL && (hit->sourceC0->flags5C & 1)) {
            fn_80129D10(1, 6);
            fn_8018A344(1, 3);
            fn_8009FEC0(0x34, 3, 6);
            fn_8009FEC0(0x32, 3, 6);
            fn_8009FEC0(0x2B, 4, 6);
            fn_8009FEC0(0x2A, 4, 6);
            fn_8009FEC0(0x77, 4, 6);
            e->state90++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(1244.0f, player->transform.position.y, 823.0f, 0.85f, 4.78f, 660.0f);
        lbl_803381B0->flagsA80 |= 0x2000000;
        fn_800F93A4(player, 0x35, 0, 0x80000000, 0);
        e->timerA4 = 10.0f;
        e->state90++;
        break;
    case 3:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            fn_80005378(2, 0x1E, 20.0f);
            fn_800FE8C0(entity, 3, 0);
            e->timerA4 = 5.0f;
            e->state90++;
        }
        break;
    case 4:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            lbl_803381B0->flagsA80 &= ~0x2000000;
            e->state90++;
        }
        break;
    case 5:
        if (player->transform.position.y > player->referenceY + 100.0f) {
            GAME_VIEW->cameraTargetY1AF8 = player->transform.position.y;
        }
        if (player->transform.position.y == player->referenceY) {
            e->state90++;
        }
        break;
    case 6:
        fn_80129D10(0, 0x96);
        fn_80129D10(0, 0x97);
        fn_800F93A4(player, 0x36, 0, 0x80000000, 5);
        fn_80005378(2, 0x1E, 20.0f);
        e->timerA4 = 30.0f;
        e->state90++;
        break;
    case 7:
        e->timerA4 -= 1.0f;
        if (e->timerA4 < 0.0f) {
            e->state90 = 8;
        }
        break;
    case 8:
        fn_8018A744(e, 1);
        fn_8019CF9C(e);
        break;
    }
}
