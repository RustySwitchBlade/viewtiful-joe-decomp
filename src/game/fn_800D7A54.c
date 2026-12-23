#include "game.h"

/* The object fn_800C5228 returns, kept at Game+0x52488. */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xB4 - 0x9C];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x22C - 0x110];
    u32 flags22C;
} Sprite;

/* The object this state machine runs on. */
typedef struct {
    u8 pad0[0x93];
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 timer9C;
    u8 pad9E[0xA8 - 0x9E];
    f32 valueA8;
    u8 padAC[0xBC - 0xAC];
    f32 valueBC;
    u8 padC0[0x158 - 0xC0];
    s32 value158;
} Actor;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Marker;

/* Fields of Game used here; game.h names only flagsA80, flagsA98 and modeC8C (unsigned there). */
typedef struct {
    u8 pad0[0xA80];
    u32 flagsA80;
    u8 padA84[0xA98 - 0xA84];
    u32 flagsA98;
    u8 padA9C[0xC8C - 0xA9C];
    s8 modeC8C;
    u8 padC8D[0xDF20 - 0xC8D];
    Marker markerDF20;
    u8 padDF30[0xDFF0 - 0xDF30];
    u8 valueDFF0;
    u8 padDFF1[0xDFF6 - 0xDFF1];
    u8 valueDFF6;
    u8 padDFF7[0x52488 - 0xDFF7];
    Sprite *sprite52488;
} GameWords;

#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(void *);

/* The actor's state machine on state93, 0 to 5. State 1 spawns the sprite modeC8C selects, state 2
   raises its value98 to 1.0, state 3 waits for timer9C to run out, and state 4 lowers its valueB4 over
   the last ten frames before fn_8019CAC0 takes it. Returns 1 when state 4 ends and in state 5, else 0. */
s32 fn_800D7A54(Actor *actor) {
    GameVec3 position = { 256.0f, 224.0f, 0.0f };
    Marker *marker = &GAME_WORDS->markerDF20;
    Sprite *sprite = GAME_WORDS->sprite52488;
    s32 ids[7] = { 2, 2, 2, 1, 1, 1, 1 };

    switch (actor->state93) {
    case 0:
        GAME_WORDS->flagsA80 |= 0xF8000;
        fn_8012A1C0(0);
        actor->state93++;
        /* fall through */
    case 1:
        if (fn_8012A200(0) == 0)
            break;
        fn_8012A0E4(0, ids[GAME_WORDS->modeC8C]);
        sprite = fn_800C5228(GAME_WORDS->modeC8C + 0x4A3, 0, &position, 0x1B);
        if (sprite == 0)
            break;
        sprite->flags22C |= 0x20000;
        sprite->flagsD0 |= 0x1000;
        sprite->value98 = 0.01f;
        marker->flags |= 1;
        marker->position = position;
        GAME_WORDS->sprite52488 = sprite;
        actor->timer9C = 0x212;
        actor->state93++;
        break;
    case 2:
        if (actor->timer9C < 0x1B8) {
            if (sprite->value98 <= 1.0f) {
                GAME_WORDS->flagsA98 |= 0x100;
                sprite->flagsD0 &= ~0x1000;
                actor->valueBC += 0.007f;
                sprite->value98 += actor->valueBC;
            } else {
                sprite->value98 = 1.0f;
                GAME_WORDS->flagsA80 &= ~0x8000;
                GAME_WORDS->flagsA98 &= ~0x100;
                marker->flags &= ~1;
                actor->state93++;
            }
        }
        if (GAME_WORDS->valueDFF0 == 0)
            GAME_WORDS->valueDFF0 = 4;
        else
            GAME_WORDS->valueDFF0 = 0;
        /* fall through */
    case 3:
        if (--actor->timer9C < 0) {
            actor->timer9C = 0x14;
            fn_80129D10(0, 0x8C);
            sprite->value10C = 0x1040100;
            actor->valueA8 = sprite->valueB4 / (actor->timer9C / 2);
            actor->state93++;
        }
        break;
    case 4:
        if (GAME_WORDS->valueDFF6 == 0) {
            GAME_WORDS->valueDFF6 = 4;
            GAME_WORDS->flagsA98 |= 0x800000;
        } else {
            GAME_WORDS->valueDFF6 = 0;
        }
        if (actor->timer9C < 10)
            sprite->valueB4 -= actor->valueA8;
        if (--actor->timer9C < 0) {
            fn_8019CAC0(sprite);
            GAME_WORDS->sprite52488 = 0;
            GAME_WORDS->flagsA98 &= ~0x800000;
            GAME_WORDS->flagsA80 &= ~0xF0000;
            actor->valueA8 = 0.0f;
            actor->timer9C = 0;
            actor->value158 = 0;
            actor->state93++;
            return 1;
        }
        break;
    case 5:
        return 1;
    }
    return 0;
}
