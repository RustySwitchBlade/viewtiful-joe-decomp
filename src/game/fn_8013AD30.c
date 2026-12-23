#include "game.h"

/* The entity fields this file touches, by offset: the player and the entity fn_8009F844 returns. */
typedef struct Actor {
    u8 pad0[0x184];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x2EC - 0x198];
    f32 value2EC;
} Actor;

/* The controller object; only the fields touched here are named. */
typedef struct Scene {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xD8 - 0x91];
    void *partsD8[2];
} Scene;

/* The field of the main work area (lbl_803381B0) used here that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0x52424];
    f32 value52424;
} GameWords;

#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

Actor *fn_8009F844(s32);
void fn_8009FEC0(s32, s32, s32);
int fn_800E348C(Actor *, int, int, int, int);
void fn_800FE8C0(Actor *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8013AFE0(Scene *);
void fn_801894D8(s32);
void fn_8018A344(s32, s32);
void fn_8018A744(Scene *, s32);
void fn_8018E5C4(s32, s32, s32);
void fn_8018EC5C(s32, s32);
s32 fn_80192A6C(void);
void fn_8019C7CC(void *);
void fn_8019CF9C(Scene *);

/* State 0 of state90 sets Game+0x52424 and goes on to state 1, which makes two calls. */
void fn_8013AD30(Scene *e)
{
    switch (e->state90) {
    case 0:
        GW->value52424 = -2550.0f;
        e->state90++;
        break;
    case 1:
        fn_8018E5C4(0, -1, 0);
        fn_8018EC5C(0, 0);
        break;
    }
}

/* Steps state90 from 0 to 5. State 0 makes a run of setup calls and places the entity fn_8009F844(2) returns;
   state 2 is fn_8013AFE0's, which has steps of its own. States 3 and 4 run on into state 5, which waits for
   fn_8012A200 and then calls fn_8019CF9C on the controller. */
void fn_8013ADA4(Scene *e)
{
    Actor *player = PLAYER;
    Actor *a = fn_8009F844(2);
    GameVec3 position = {0.0f, -1250.0f, 3200.0f};

    switch (e->state90) {
    case 0:
        fn_8018A344(1, 3);
        fn_8009FEC0(2, 3, 6);
        fn_8009FEC0(0x48, 3, 6);
        fn_8009FEC0(0x49, 3, 6);
        fn_8009FEC0(0xDC, 4, 6);
        fn_8009FEC0(0xDC, 4, 6);
        if (a != NULL) {
            a->position184 = position;
            a->value2EC = GAME_PI;
            a->angle194 = GAME_PI;
            fn_800FE8C0(a, 6, 0);
            fn_800E348C(a, 10, 0, 0, 11);
        }
        e->state90++;
        fn_8012A478();
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(0x34);
            e->state90++;
        }
        break;
    case 2:
        fn_8013AFE0(e);
        break;
    case 3:
        fn_8012A1C0(0);
        e->state90++;
        /* fall through */
    case 4:
        if (a != NULL) {
            fn_800FE8C0(a, 1, 0);
        }
        fn_80192A6C();
        player->value2EC = 0.0f;
        player->angle194 = 0.0f;
        lbl_803381B0->flagsC5C |= 0x80000000;
        fn_8018A744(e, 1);
        fn_8019C7CC(e->partsD8[0]);
        fn_8019C7CC(e->partsD8[1]);
        fn_801894D8(1);
        e->state90++;
        /* fall through */
    case 5:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 3);
            fn_8019CF9C(e);
        }
        break;
    }
}
