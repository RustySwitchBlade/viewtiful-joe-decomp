#include "game.h"

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x9A];
    u8 value9A;
    u8 pad9B[0x9D4 - 0x9B];
    f32 value9D4;
    f32 value9D8;
} Actor;

typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xD8 - 0x92];
    Actor *actorD8;
} StageCtl;

/* The word of Game this file reads. */
typedef struct {
    u8 pad0[0x128];
    u32 flags128;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

Actor *fn_8009F844(s32);
void fn_800D7704(GameVec3, GameVec3, s32, s32);
void fn_800D79D8(void);
void fn_800FE8C0(void *, s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* A state machine on state91: calls fn_800D7704 with two fixed positions, waits until fn_8009F844(0xB) returns NULL, sets two
   fields of the entity fn_8009F844(0x51) returns, then waits for flag 0x40000000 of flags128 and ends with fn_8019CF9C. */
void fn_8015D9C4(StageCtl *e) {
    GameVec3 second = { 0.0f, -141.0f, 4840.0f };
    GameVec3 first = { 0.0f, -141.0f, 3960.0f };
    Actor *actor;

    switch (e->state91) {
    case 0:
        fn_800FE8C0(e->actorD8, 1, 0);
        fn_8018A744(e, 1);
        e->state91++;
        break;
    case 1:
        fn_800D7704(first, second, 1, 1);
        e->state91++;
        break;
    case 2:
        if (fn_8009F844(0xB) == NULL) {
            e->state91++;
        }
        break;
    case 3:
        actor = fn_8009F844(0x51);
        if (actor != NULL) {
            actor->value9D4 = -60.0f;
            actor->value9D8 = 75.0f;
        }
        fn_800D79D8();
        e->state91++;
        break;
    case 4:
        if (GAME_WORDS->flags128 & 0x40000000) {
            actor = fn_8009F844(0x51);
            if (actor != NULL) {
                GAME_WORDS->flags128 |= 0x10000000;
                fn_800FE8C0(actor, 1, 0);
                actor->value9A = 0x51;
                fn_8019CF9C(e);
            }
        }
        break;
    }
}
