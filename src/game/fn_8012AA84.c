#include "game.h"

#define PI 3.14159274f

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0xD8];
    struct Actor *objD8;
    struct Actor *objDC;
} Ctl;

/* The entity fields this function touches (the player, the entities and the stage's objects). */
typedef struct Actor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0x19C - 0x95];
    GameVec3 vector19C;
    u8 pad1A8[0x794 - 0x1A8];
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0xFAC - 0x7AC];
    s16 valueFAC;
    s16 valueFAE;
    u8 padFB0[0x1270 - 0xFB0];
} Actor;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[4];
    Actor *entities;
    u8 pad8[0x38 - 8];
    u32 entityCount;
    u8 pad3C[0xF1 - 0x3C];
    s8 valueF1;
    u8 padF2[0x144 - 0xF2];
    u32 flags144;
    u8 pad148[0xAB0 - 0x148];
    u32 flagsAB0;
    u8 padAB4[0xC58 - 0xAB4];
    s32 flagsC58;
    u8 padC5C[0x524B4 - 0xC5C];
    f32 value524B4;
    f32 value524B8;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

#define PLAYER ((Actor *)&lbl_802C6280)

f32 fn_8019D704(void);
Actor *fn_8011C894(s32);
s32 fn_8018A114(GameVec3 *, s32);
void fn_80006D98(f32, f32, f32);

/* The fn_8012A98C handler for kind90 == 1: updates the entities' counters and groups, the flags of
   the two objects fn_8012A9C4 made and of two others, and two random values in Game. */
void fn_8012AA84(Ctl *ctl) {
    Actor *player = PLAYER;
    Actor *e;
    Actor *o;

    if (GAME_WORDS->flagsC58 < 0 && GAME_WORDS->valueF1 <= 1) {
        for (e = GAME_WORDS->entities; e < GAME_WORDS->entities + GAME_WORDS->entityCount; e++) {
            if (e->state94 == 0 && e->kind90 == 6) {
                e->valueFAC = 800;
                e->valueFAE = 800;
            }
        }
    }
    if (GAME_WORDS->flags144 & 0x10000000) {
        o = fn_8011C894(0x9E);
        if (o != NULL) {
            o->flags7A8 &= ~0x20;
            o->flags8C &= ~4;
        }
    }
    if (GAME_WORDS->flags144 & 0x08000000) {
        e = ctl->objD8;
        if (e != NULL) {
            e->flags8C |= 0x40;
        }
        e = ctl->objDC;
        if (e != NULL) {
            e->flags8C |= 0x40;
        }
    }
    GAME_WORDS->value524B4 = fn_8019D704() * 30.0f;
    GAME_WORDS->value524B8 = fn_8019D704() * 30.0f;
    if (GAME_WORDS->flagsAB0 & 0x10000) {
        player->group794 = 1;
    } else {
        player->group794 = 0;
    }
    for (e = GAME_WORDS->entities; e < GAME_WORDS->entities + GAME_WORDS->entityCount; e++) {
        if (e->state94 == 9 || e->state94 == 0x55) {
            if (fn_8018A114(&e->vector19C, 15) != 0) {
                e->group794 = 1;
            } else {
                e->group794 = 0;
            }
        }
    }
    fn_80006D98(21664.0f, 1000.0f, PI / 6);
    if (GAME_WORDS->flagsAB0 & 0x20) {
        o = fn_8011C894(0x1C0);
        if (o != NULL) {
            o->flags7A8 &= ~2;
            o->flags8C &= ~4;
        }
    }
}
