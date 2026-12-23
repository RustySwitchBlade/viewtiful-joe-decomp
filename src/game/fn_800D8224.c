#include "game.h"

/* The two fields read here. */
typedef struct {
    u8 pad0[0x94];
    u8 id94;
    u8 pad95[0x97 - 0x95];
    u8 kind97;
} Actor;

typedef struct {
    u8 pad0[0x160];
    s8 value160;
} GameWords;

#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* Returns the row of the table lbl_802230B8 that fn_800D8318 uses for the actor: by Game+0x160 for kind 1,
   by its id for kind 3, else 0. */
s32 fn_800D8224(Actor *actor)
{
    s32 row = 0;

    if (actor->kind97 == 1) {
        if (GAME_WORDS->value160 == 6) row = 1;
        if (GAME_WORDS->value160 == 7) row = 2;
        if (GAME_WORDS->value160 == 8) row = 3;
    }
    if (actor->kind97 == 3) {
        if (actor->id94 == 4) row = 4;
        if (actor->id94 == 0xA9) row = 4;
        if (actor->id94 == 6) row = 5;
        if (actor->id94 == 7) row = 6;
        if (actor->id94 == 0x84) row = 7;
        if (actor->id94 == 0xDE) row = 8;
        if (actor->id94 == 0xDF) row = 9;
        if (actor->id94 == 0xE2) row = 7;
        if (actor->id94 == 0xE3) row = 8;
        if (actor->id94 == 0xE6) row = 10;
        if (actor->id94 == 0xE7) row = 11;
        if (actor->id94 == 0xE8) row = 1;
    }
    return row;
}
