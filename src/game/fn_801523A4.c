#include "game.h"

/* The controller object this function steps; only the fields it touches are named. */
typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 stepA4;
    f32 timerA8;
    f32 timerAC;
    u8 padB0[0xD8 - 0xB0];
    GameEntity *entityD8;
    u8 padDC[0x1A2 - 0xDC];
    s16 value1A2;
} Scene;

/* The block at Game+0xDF20: a flag word and a position. */
typedef struct Marker {
    u32 flags;
    GameVec3 position;
} Marker;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0xDF20];
    Marker markerDF20;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void *memset();
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_800F89C4(GameMatrix, GameVec3);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void fn_800FE8C0(void *, s32, s32);
void fn_800FE8D8(void *, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
s32 fn_8012A0C4(s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A368(s32);
s32 fn_8012A4B0(void);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_8019D768(GameVec3, GameVec3 *);

/* Steps state91 from 0 to 7 and state92 from 0 to 2. From state91 4 on, entityD8 moves by stepA4 along its
   facing angle until timerA8 passes 120. Does no step when fn_8018AC50 returns nonzero. */
void fn_801523A4(Scene *e) {
    GameVec3 move;
    GameVec3 delta;
    GameMatrix matrix;
    GameEntity *entity = e->entityD8;
    GameEntity *player = &lbl_802C6280;

    memset(&move, 0, sizeof(GameVec3));
    memset(&delta, 0, sizeof(GameVec3));
    if (fn_8018AC50(e, NULL, NULL)) {
        fn_800FE8C0(e, 2, 0);
        return;
    }
    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(player->transform.position.x + 40.0f, player->transform.position.y + 80.0f,
                    player->transform.position.z + 130.0f, -0.27f, 4.57f, 550.0f);
        e->stepA4 = 0.0f;
        fn_80129D10(1, 0x1F);
        e->state91++;
        break;
    case 1:
        if (fn_8012A0C4(1, 0x1F) == 0) {
            if (!fn_8012A4B0()) {
                return;
            }
            fn_8012A368(0x13);
            e->state91++;
        }
        break;
    case 2:
        e->stepA4 += 0.5f;
        if (e->stepA4 > 10.0f) {
            e->stepA4 = 10.0f;
        }
        entity->position184.y += e->stepA4;
        if (entity->position184.y > 770.0f) {
            entity->position184.y = 770.0f;
            e->stepA4 = -10.0f;
            e->timerAC = 0.0f;
            e->state91++;
        }
        break;
    case 3:
        e->timerAC += 1.0f;
        if (e->timerAC > 30.0f) {
            lbl_803381B0->flagsA98 |= 0x80000000;
            e->state91++;
        }
        break;
    case 4:
        e->stepA4 += 0.5f;
        if (e->stepA4 > 0.0f) {
            e->state91++;
            e->stepA4 = 50.0f;
        }
        /* fall through */
    case 5:
        if (e->state91 == 4) {
            e->stepA4 -= 0.2f;
        }
        /* fall through */
    case 6:
        if (e->state91 > 3) {
            lbl_803381B0->flagsA98 |= 0x500;
            if (e->timerA8 < 60.0f) {
                fn_8019D768(entity->vector19C, &GAME_WORDS->markerDF20.position);
                GAME_WORDS->markerDF20.flags |= 1;
            } else {
                lbl_803381B0->flagsA98 &= ~0x400;
                lbl_803381B0->flagsA98 &= ~0x100;
                fn_80005378(2, 10, 30.0f);
                e->state91++;
            }
        }
        /* fall through */
    case 7:
        move.z = e->stepA4;
        delta.y = entity->angle194;
        fn_800F89C4(matrix, delta);
        PSMTXMultVec(matrix, &move, &delta);
        entity->position184.x += delta.x;
        entity->position184.y += delta.y;
        entity->position184.z += delta.z;
        e->timerA8 += 1.0f;
        if (e->timerA8 > 120.0f) {
            fn_800FE8D8(e, 2, 0, e->state92, 0);
            return;
        }
        break;
    }
    switch (e->state92) {
    case 0:
        if (e->state91 > 1) {
            fn_8012A1C0(0);
            e->state92++;
        }
        break;
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            e->value1A2 = 1;
            e->state92++;
        }
        break;
    }
}
